#!/bin/bash
export PATH="/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:$PATH"
LOG="/home/balle/code/cron.log"

echo "=== Démarrage start_vision.sh : $(date) ===" >> "$LOG"

while true; do
    ssid=$(iwgetid -r 2>/dev/null)
    ip=$(hostname -I | awk '{print $1}')
    echo "$(date) | ssid='$ssid' | ip='$ip'" >> "$LOG"

    if { [ "$ssid" = "vision" ] || [ "$ssid" = "RAPHAEL_6598" ]; } && [ -n "$ip" ]; then
        echo "$(date) | Connexion OK, lancement de stream_two_way.py" >> "$LOG"
        break
    fi
    sleep 2
done

cd /home/balle/code || exit 1
exec /home/balle/vision_venv/bin/python /home/balle/code/stream_two_way.py >> "$LOG" 2>&1