import cv2
import numpy as np
from sam2.build_sam import build_sam2_camera_predictor
import mediapipe as mp
from mediapipe.tasks import python
from mediapipe.tasks.python import vision
from ultralytics import YOLO
import urllib.request
import os
import math
import cv2
import socket
import pickle
import struct

client_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
client_socket.connect(('192.168.137.74', 65432))


def send_position(position):
    client_socket.send(f"{position}\n".encode("utf-8"))

rx_buf = b""

def get_img():
    global rx_buf
    payload_size = struct.calcsize("<Q")

    while len(rx_buf) < payload_size:
        packet = client_socket.recv(4096)
        if not packet:
            return None
        rx_buf += packet

    packed_msg_size = rx_buf[:payload_size]
    rx_buf = rx_buf[payload_size:]
    msg_size = struct.unpack("<Q", packed_msg_size)[0]

    # Un JPEG ESP32 dépasse rarement quelques centaines de Ko
    if msg_size == 0 or msg_size > 1_000_000:
        raise ValueError(f"msg_size anormal ({msg_size}) : flux TCP désynchronisé")

    while len(rx_buf) < msg_size:
        packet = client_socket.recv(4096)
        if not packet:
            raise ConnectionError("Connexion fermée avant la fin de l'image")
        rx_buf += packet

    frame_data = rx_buf[:msg_size]
    rx_buf = rx_buf[msg_size:]

    arr = np.frombuffer(frame_data, dtype=np.uint8)
    return cv2.imdecode(arr, cv2.IMREAD_COLOR)

def detect(bbox, first_frame):
    first_turn = True
    tracking_i = 0

    while True:
        frame = get_img()
        if not frame.any():
            print("break")
            break

        frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)

        width, height = frame.shape[:2][::-1]
        if first_turn:
            predictor.load_first_frame(first_frame)
            first_turn = False

            ann_frame_idx = 0  # the frame index we interact with

            # First annotation
            ann_obj_id = 1  # give a unique id to each object we interact with (it can be any integers)
            ##! add points, `1` means positive click and `0` means negative click
            labels = np.array([1], dtype=np.int32)

            _, out_obj_ids, out_mask_logits = predictor.add_new_prompt(frame_idx=ann_frame_idx, obj_id=ann_obj_id, bbox=bbox)
            send_position("Rien")

        else:
            out_obj_ids, out_mask_logits = predictor.track(frame)

            all_mask = np.zeros((height, width, 3), dtype=np.uint8)
            all_mask[..., 1] = 255
            # print(all_mask.shape)
            for i in range(0, len(out_obj_ids)):
                out_mask = (out_mask_logits[i] > 0.0).permute(1, 2, 0).cpu().numpy().astype(np.uint8) * 255
                hue = (i + 3) / (len(out_obj_ids) + 3) * 255
                all_mask[out_mask[..., 0] == 255, 0] = hue
                all_mask[out_mask[..., 0] == 255, 2] = 255
            
            x, y, w, h = cv2.boundingRect(out_mask)


            box =  [[x, y], [x + w, y + h]]

            center = (x + w//2, y+h//2) # À voir !

            cv2.rectangle(frame, (box[0][0], box[0][1]), (box[1][0], box[1][1]), (0, 255, 0), 3)
            cv2.circle(frame, center, 5, (0, 0, 255), -1)
            
            all_mask = cv2.cvtColor(all_mask, cv2.COLOR_HSV2RGB)
            frame = cv2.addWeighted(frame, 1, all_mask, 0.5, 0)
            send_position(width/2 - center[1])
        cv2.imshow("Target Location Tracker", frame)
        

        if cv2.waitKey(1) & 0xFF == ord("q"):
            print("break q")
            break
        elif cv2.waitKey(1) & 0xFF == ord('r'):
            start()

def download_model_if_missing():
    if not os.path.exists(MODEL_PATH):
        urllib.request.urlretrieve(MODEL_URL, MODEL_PATH)

def is_thumbs_up(landmarks):
    def dist(p1, p2):
        return math.hypot(p1.x - p2.x, p1.y - p2.y)
    wrist = landmarks[0]
    d_index_mcp, d_index_tip   = dist(landmarks[5], wrist), dist(landmarks[8], wrist)
    d_middle_mcp, d_middle_tip = dist(landmarks[9], wrist), dist(landmarks[12], wrist)
    d_ring_mcp, d_ring_tip     = dist(landmarks[13], wrist), dist(landmarks[16], wrist)
    d_pinky_mcp, d_pinky_tip   = dist(landmarks[17], wrist), dist(landmarks[20], wrist)

    index_closed  = d_index_tip < d_index_mcp * 1.3
    middle_closed = d_middle_tip < d_middle_mcp * 1.3
    ring_closed   = d_ring_tip < d_ring_mcp * 1.3
    pinky_closed  = d_pinky_tip < d_pinky_mcp * 1.3
    thumb_up = landmarks[4].y < landmarks[2].y and landmarks[4].y < landmarks[5].y

    return index_closed and middle_closed and ring_closed and pinky_closed and thumb_up

def start():
    download_model_if_missing()
    print(1)
    yolo_model = YOLO("code_pi/vision_2/yolov8n.pt")

    base_options = python.BaseOptions(model_asset_path=MODEL_PATH)
    options = vision.HandLandmarkerOptions(
        base_options=base_options,
        num_hands=2,
        min_hand_detection_confidence=0.5
    )
    hand_detector = vision.HandLandmarker.create_from_options(options)

    while True:
        print(2)
        frame = get_img()
        if frame is None:
            break
         
        h, w, _ = frame.shape

        # Run YOLO Tracking
        results = yolo_model.track(
            source=frame,
            persist=True,
            classes=[0],
            tracker="bytetrack.yaml",
            verbose=False
        )
        print(3)

        # Detect hands for locking trigger
        rgb_frame = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
        mp_image = mp.Image(image_format=mp.ImageFormat.SRGB, data=rgb_frame)
        hand_results = hand_detector.detect(mp_image)
        print(3.5)

        # Handle target lock trigger
        if hand_results.hand_landmarks:
            for hand_landmarks in hand_results.hand_landmarks:
                if is_thumbs_up(hand_landmarks):
                    hx, hy = int(hand_landmarks[4].x * w), int(hand_landmarks[4].y * h)
                    if results and len(results[0].boxes) > 0:
                        for box in results[0].boxes:
                            if box.id is not None:
                                x1, y1, x2, y2 = map(int, box.xyxy[0])
                                if x1 <= hx <= x2 and y1 <= hy <= y2:
                                    print("box : ", x1, y1, x2, y2)
                                    bbox = np.array([[x1, y1], [x2, y2]], dtype=np.float32)
                                    send_position("Rien")
                                    detect(bbox, rgb_frame)

        cv2.imshow("Target Location Tracker", frame)
        print(4)
        send_position("Rien")
        key = cv2.waitKey(1) & 0xFF
        if key == ord('q'):
            break

    cv2.destroyAllWindows()

MODEL_PATH = "code_pi/vision_2/hand_landmarker.task"
MODEL_URL = "https://storage.googleapis.com/mediapipe-models/hand_landmarker/hand_landmarker/float16/1/hand_landmarker.task"

sam2_checkpoint = "code_pi/vision_2/checkpoints/sam2.1_hiera_tiny.pt"
model_cfg = "configs/sam2.1/sam2.1_hiera_t.yaml"

predictor = build_sam2_camera_predictor(model_cfg, sam2_checkpoint, device = 'cuda')


cap = cv2.VideoCapture(0)

start()

cv2.waitKey(0)
cv2.destroyAllWindows()

