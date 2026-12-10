import cv2
import socket
import struct
import numpy as np

client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client_socket.connect(('192.168.137.197', 65432))


def send_position(position):
    client_socket.send(f"{position}\n".encode("utf-8"))

def get_img():
    data = b""
    payload_size = struct.calcsize("Q")
    while len(data) < payload_size:
        packet = client_socket.recv(4 * 1024)  # 4K buffer size
        if not packet:
            break
        data += packet
    if not data:
        return
    packed_msg_size = data[:payload_size]
    data = data[payload_size:]
    msg_size = struct.unpack("Q", packed_msg_size)[0]
    print(len(data))
    print("msg_size:", msg_size)
    while len(data) < msg_size:
            packet = client_socket.recv(4096)
            if not packet:
                raise ConnectionError("Connexion fermée avant la fin de l'image")
            data += packet
    frame_data = data[:msg_size]
    data = data[msg_size:]
    arr = np.frombuffer(frame_data, dtype=np.uint8)
    img_cv = cv2.imdecode(arr, cv2.IMREAD_COLOR)
    return img_cv


while True:
    img_cv = get_img()
    send_position(3)

    cv2.imshow('Client', img_cv)

    if cv2.waitKey(1) == 13:
        break

client_socket.close()
cv2.destroyAllWindows()