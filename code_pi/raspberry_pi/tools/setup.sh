#!/bin/bash

python3 -m venv vision_venv
source vision_venv/bin/activate

pip install pyserial opencv-python-headless

chmod +x /home/balle/code/start_vision.sh
mkdir -p /etc/cron.d
echo "@reboot /home/balle/code/start_vision.sh" >> /etc/cron.d/start_automatically