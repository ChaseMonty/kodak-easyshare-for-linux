gcc easyshare_dump.c -o easyshare_dump $(pkg-config --cflags --libs libgphoto2)
./easyshare_dump
