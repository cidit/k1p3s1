import cv2
import socket
import pickle
import struct
import time

HOST = "192.168.137.81"  # Ip du serveur
PORT = 65432  # Port du serveur



client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect((HOST, PORT))

def get_img():
    data = b""
    payload_size = struct.calcsize("Q")
    while len(data) < payload_size:
        packet =  client.recv(4 * 1024)  # 4K buffer size
        if not packet:
            break
        data += packet
    if not data:
        return
    packed_msg_size = data[:payload_size]
    data = data[payload_size:]
    msg_size = struct.unpack("Q", packed_msg_size)[0]
    while len(data) < msg_size:
        data +=  client.recv(4 * 1024)  # 4K buffer size
    frame_data = data[:msg_size]
    data = data[msg_size:]
    frame = pickle.loads(frame_data)
    return frame

    
def send_position(position):
    client.send(f"{position}\n".encode("utf-8"))

i =0
while True :
    i+=1
    frame = get_img()
    if frame.any() :
        cv2.imshow('Client', frame)
    if (i>4):
        time.sleep(2)
    send_position(3)

    if cv2.waitKey(1) == 13:
        break

client.close()
cv2.destroyAllWindows()