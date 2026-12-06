# Config PI 2W (os lite 64 bits)
Nom d'hôte : pandas3
Nom d'utilisateur : balle
Mot de passe : pingpong

## Étape d'utilisation :
1. Démarrer le partage de connection
2. ssh balle@192.168.137.81
3. pingpong

## Utilisation de WinSCP
1. Établire une nouvelle conection et suivre les étapes dictée. (permet de voir le bureau à distance)


## Référence pour les caméras : https://pip-assets.raspberrypi.com/categories/652-raspberry-pi-camera-module-2/documents/RP-008156-DS-6-picamera2-manual.pdf
et les cameras USB
https://raspberrypi-guide.github.io/electronics/using-usb-webcams 

## Référence pour le stream : https://pypi.org/project/picamera2-webstream/ 
et 
https://medium.com/@anshulsjr6/building-a-basic-video-streaming-application-in-python-with-opencv-cfb6995e2479 

## Utilisation de ssh host vs code
1. Installer remote ssh pour VS-code
2. Établire une connection et choisire linux lors de la connection. 
3. S'assurer que le fichier de config ressemble à : 
```
Host pandas3
    HostName 192.168.137.81
    User balle
```
4. Si jamais on fait une réécriture de la carte, exécuter ça dans vs code : ssh-keygen -R 192.168.137.81

## Organisation des fichiers et venv
Le venv se situe : /home/balle/vision_venv
On l'active comme cela : source vision_venv/bin/activate

## Utilisation de la camera :
On peut télécharger : sudo apt install fswebcam 
Pour prendre des images avec le terminal : fswebcam -r 1280x720 --no-banner image1.jp

Important : installer cette version d'OpenCV : pip install opencv-python-headless