if [[ ! -d lofsdisk ]]; then
    mkdir lofsdisk
fi

fallocate -l 50M lofs.img

loop_device=`sudo losetup -f --show lofs.img`

sudo mkfs.ext4 $loop_device
sudo mount -o rwx $loop_device lofsdisk

sudo chmod 777 lofsdisk
