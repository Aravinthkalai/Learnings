/*
Demo of execve() system call
*/

#include<stdio.h>
#include<stdlib.h>
#include<unistd.h>
#include<string.h>


int main(int argc, char *argv[]){
    char *argVec[10] = { "welcome", "to", "lsp",NULL}; // argVec is a array of char*
    char *envVec[] = { "ENV1=10", "ENV2=100", "ENV3=1000",NULL };

    execve(argv[1], argVec, envVec);
    printf("\n This line is not executed in program1\n");
    exit(0);
}

/*Output 

vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc execve_p1.c -o execve_p1
vboxuser@ubuntu:~/Desktop/sys_prog_code$ gcc execve_p2.c -o execve_p2
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./execve_p2 param1 param2

executing program2
argv[0] = ./execve_p2
argv[1] = param1
argv[2] = param2
environ: SHELL=/bin/bash
environ: COLORTERM=truecolor
environ: TERM_PROGRAM_VERSION=1.114.0
environ: PWD=/home/vboxuser/Desktop/sys_prog_code
environ: LOGNAME=vboxuser
environ: XDG_SESSION_TYPE=tty
environ: HOME=/home/vboxuser
environ: LANG=en_US.UTF-8
environ: LS_COLORS=rs=0:di=01;34:ln=01;36:mh=00:pi=40;33:so=01;35:do=01;35:bd=40;33;01:cd=40;33;01:or=40;31;01:mi=00:su=37;41:sg=30;43:ca=00:tw=30;42:ow=34;42:st=37;44:ex=01;32:*.tar=01;31:*.tgz=01;31:*.arc=01;31:*.arj=01;31:*.taz=01;31:*.lha=01;31:*.lz4=01;31:*.lzh=01;31:*.lzma=01;31:*.tlz=01;31:*.txz=01;31:*.tzo=01;31:*.t7z=01;31:*.zip=01;31:*.z=01;31:*.dz=01;31:*.gz=01;31:*.lrz=01;31:*.lz=01;31:*.lzo=01;31:*.xz=01;31:*.zst=01;31:*.tzst=01;31:*.bz2=01;31:*.bz=01;31:*.tbz=01;31:*.tbz2=01;31:*.tz=01;31:*.deb=01;31:*.rpm=01;31:*.jar=01;31:*.war=01;31:*.ear=01;31:*.sar=01;31:*.rar=01;31:*.alz=01;31:*.ace=01;31:*.zoo=01;31:*.cpio=01;31:*.7z=01;31:*.rz=01;31:*.cab=01;31:*.wim=01;31:*.swm=01;31:*.dwm=01;31:*.esd=01;31:*.avif=01;35:*.jpg=01;35:*.jpeg=01;35:*.mjpg=01;35:*.mjpeg=01;35:*.gif=01;35:*.bmp=01;35:*.pbm=01;35:*.pgm=01;35:*.ppm=01;35:*.tga=01;35:*.xbm=01;35:*.xpm=01;35:*.tif=01;35:*.tiff=01;35:*.png=01;35:*.svg=01;35:*.svgz=01;35:*.mng=01;35:*.pcx=01;35:*.mov=01;35:*.mpg=01;35:*.mpeg=01;35:*.m2v=01;35:*.mkv=01;35:*.webm=01;35:*.webp=01;35:*.ogm=01;35:*.mp4=01;35:*.m4v=01;35:*.mp4v=01;35:*.vob=01;35:*.qt=01;35:*.nuv=01;35:*.wmv=01;35:*.asf=01;35:*.rm=01;35:*.rmvb=01;35:*.flc=01;35:*.avi=01;35:*.fli=01;35:*.flv=01;35:*.gl=01;35:*.dl=01;35:*.xcf=01;35:*.xwd=01;35:*.yuv=01;35:*.cgm=01;35:*.emf=01;35:*.ogv=01;35:*.ogx=01;35:*.aac=00;36:*.au=00;36:*.flac=00;36:*.m4a=00;36:*.mid=00;36:*.midi=00;36:*.mka=00;36:*.mp3=00;36:*.mpc=00;36:*.ogg=00;36:*.ra=00;36:*.wav=00;36:*.oga=00;36:*.opus=00;36:*.spx=00;36:*.xspf=00;36:*~=00;90:*#=00;90:*.bak=00;90:*.crdownload=00;90:*.dpkg-dist=00;90:*.dpkg-new=00;90:*.dpkg-old=00;90:*.dpkg-tmp=00;90:*.old=00;90:*.orig=00;90:*.part=00;90:*.rej=00;90:*.rpmnew=00;90:*.rpmorig=00;90:*.rpmsave=00;90:*.swp=00;90:*.tmp=00;90:*.ucf-dist=00;90:*.ucf-new=00;90:*.ucf-old=00;90:
environ: SSH_CONNECTION=10.0.2.2 51685 10.0.2.15 22
environ: VSCODE_PYTHON_AUTOACTIVATE_GUARD=1
environ: LESSCLOSE=/usr/bin/lesspipe %s %s
environ: XDG_SESSION_CLASS=user
environ: TERM=xterm-256color
environ: LESSOPEN=| /usr/bin/lesspipe %s
environ: USER=vboxuser
environ: SHLVL=1
environ: XDG_SESSION_ID=4
environ: XDG_RUNTIME_DIR=/run/user/1000
environ: SSH_CLIENT=10.0.2.2 51685 22
environ: DEBUGINFOD_URLS=https://debuginfod.ubuntu.com 
environ: XDG_DATA_DIRS=/usr/share/gnome:/usr/local/share:/usr/share:/var/lib/snapd/desktop
environ: BROWSER=/home/vboxuser/.vscode-server/cli/servers/Stable-e7fb5e96c0730b9deb70b33781f98e2f35975036/server/bin/helpers/browser.sh
environ: PATH=/home/vboxuser/.vscode-server/cli/servers/Stable-e7fb5e96c0730b9deb70b33781f98e2f35975036/server/bin/remote-cli:/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin:/usr/games:/usr/local/games:/snap/bin
environ: DBUS_SESSION_BUS_ADDRESS=unix:path=/run/user/1000/bus
environ: TERM_PROGRAM=vscode
environ: VSCODE_IPC_HOOK_CLI=/run/user/1000/vscode-ipc-df8acb14-f0a0-4a3c-bb63-222ee6bcc129.sock
environ: _=./execve_p2
environ: OLDPWD=/home/vboxuser/Desktop
vboxuser@ubuntu:~/Desktop/sys_prog_code$ ./execve_p1 execve_p2

executing program2
argv[0] = welcome
argv[1] = to
argv[2] = lsp
environ: ENV1=10
environ: ENV2=100
environ: ENV3=1000
vboxuser@ubuntu:~/Desktop/sys_prog_code$ 

*/