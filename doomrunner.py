import mss
import cv2
import numpy as np
import os

pipe_path = "/tmp/doom_pipe"
print(f"Waiting for simulator to connect to {pipe_path}...")

pipe = open(pipe_path, "wb")
print("Connected! Streaming...")
monitor = {"top": 0, "left": 0, "width": 640, "height": 480}

with mss.mss() as sct:
    while True:
        img = np.array(sct.grab(monitor))
        
        resized = cv2.resize(img[:, :, :3], (480, 320))
        b = resized[:, :, 0].astype(np.uint16)
        g = resized[:, :, 1].astype(np.uint16)
        r = resized[:, :, 2].astype(np.uint16)
        
        rgb565 = ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3)
        
        try:
            pipe.write(rgb565.tobytes())
            pipe.flush()
        except BrokenPipeError:
            print("Simulator disconnected. Exiting...")
            break

pipe.close()
