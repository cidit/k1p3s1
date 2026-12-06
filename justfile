pi-upload : 
    rsync -rlptzv --progress --delete --exclude=.git --filter='dir-merge,-n /.gitignore' ./pi "admin@cid-pi-02W.local:/home/admin/project"

pi-download : 
    rsync -rlptzv --progress --delete --exclude=.git --filter='dir-merge,-n /.gitignore' "admin@cid-pi-02W.local:/home/admin/projects" ./pi