import cv2
import socket
import pickle
import struct
import time
import numpy as np
HOST = "192.168.137.252"  # Ip du serveur
PORT = 65432  # Port du serveur



client = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client.connect((HOST, PORT))

def get_img():
    data = b""
    payload_size = struct.calcsize("Q")
    #print(payload_size)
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
    frame = cv2.imdecode(
    np.frombuffer(frame_data, dtype=np.uint8),
    cv2.IMREAD_COLOR
)
    arr = np.frombuffer(frame_data, dtype=np.uint8)
    frame = cv2.imdecode(arr, cv2.IMREAD_COLOR)
    return frame



def send_position(position):
    client.send(f"{position}\n".encode("utf-8"))


while True :
    frame = get_img()
    if frame.any() :
        cv2.imshow('Client', frame)

    send_position(3)

    if cv2.waitKey(1) == 13:
        break

client.close()
cv2.destroyAllWindows()