import cv2
import socket
import struct
import serial
import time
 
from picamera2 import Picamera2
 
WIDTH = 640
HEIGHT = 480
FPS = 30
JPEG_QUALITY = 75
picam2 = Picamera2()
config = picam2.create_video_configuration(
    main={"size": (WIDTH, HEIGHT), "format": "RGB888"},
    controls={"FrameRate": FPS},
)
picam2.configure(config)
picam2.start()
 
 
# cap = cv2.VideoCapture(0)
# cap.set(cv2.CAP_PROP_BUFFERSIZE, 1)
 
HOST = "0.0.0.0"
PORT = 65432
 
 
 
uart = serial.Serial("/dev/serial0", 115200, timeout=1)
 
# appelle la fonction ou tu veux
def send_offset_to_arduino(offset: float):
    command = f"OFFSET {offset} \n"
    uart.write(command.encode('utf-8'))
    #uart.flush()
 
def send_lost_to_arduino():
    command = f"lost \n"
    uart.write(command.encode('utf-8'))
 
while True:
    try:
        with socket.socket(socket.AF_INET, socket.SOCK_STREAM) as serveur:
            serveur.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            serveur.bind((HOST, PORT))
            serveur.listen()
 
            while True:
                conn, addr = serveur.accept()
                with conn:
                    print(f"Connected by {addr}")
                    while True:
                        # cap.grab()
                        # ret, frame = cap.read()
                        # if not ret or frame is None:
                        #     continue
                        # print("frame aquired")
                        # ok, enc = cv2.imencode(".jpg", frame, [int(cv2.IMWRITE_JPEG_QUALITY), 65])
 
 
 
                        # Picamera2 returns RGB; convert to BGR for OpenCV imencode
                        rgb_frame = picam2.capture_array("main")
                        if rgb_frame is None or rgb_frame.size == 0:
                            time.sleep(0.01)
                            continue
                        print("frame aquired")
 
                        bgr_frame = cv2.cvtColor(rgb_frame, cv2.COLOR_RGB2BGR)
                        ok, jpg = cv2.imencode(
                            ".jpg", bgr_frame, [int(cv2.IMWRITE_JPEG_QUALITY), JPEG_QUALITY]
                        )
 
                        if not ok:
                            print("failed to encode")
                            continue
                        # frame_data = enc.tobytes()
                        frame_data = jpg.tobytes()
 
                        try:
                            conn.sendall(struct.pack("Q", len(frame_data)))
                            conn.sendall(frame_data)
 
                            data = conn.recv(1024)
                            if not data:
                                print("Client déconnecté")
                                send_lost_to_arduino()
                                break
                            print("Reçu :", data)
                            try :
                                send_offset_to_arduino(float(data.decode('utf-8')))
                            except (ValueError):
                                pass
                        except (BrokenPipeError, ConnectionResetError):
                            print("Connexion perdue pendant l'envoi")
                            send_lost_to_arduino()
                            break
    except:
        pass
 
# cap.release()
picam2.stop()
uart.close() # fin du code