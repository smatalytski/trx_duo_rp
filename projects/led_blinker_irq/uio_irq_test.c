// arm-linux-gnueabihf-gcc -march=armv7-a -mtune=cortex-a9 -mfpu=neon -mfloat-abi=hard -o uio_irq_test uio_irq_test.c

#include <stdio.h>
#include <unistd.h>
#include <stdint.h>
#include <fcntl.h>
#include <sys/mman.h>

#define GPIO_DATA_OFFSET 0x00 
#define GPIO_TRI_OFFSET 0x04 
#define GPIO_DATA2_OFFSET 0x08 
#define GPIO_TRI2_OFFSET 0x0C 
#define GPIO_GLOBAL_IRQ 0x11C 
#define GPIO_IRQ_CONTROL 0x128 
#define GPIO_IRQ_STATUS 0x120

void reg_write(void *reg_base, unsigned long offset, unsigned long value) 
{ 
	*((volatile unsigned long *)(reg_base + offset)) = value; 
}

unsigned long reg_read(void *reg_base, unsigned long offset) 
{ 
	return *((volatile unsigned long *)(reg_base + offset)); 
} 

int main ()
{
    // TODO: find the proper uio* name
    int fd;
    if((fd = open("/dev/uio0", O_RDWR)) < 0)
    {
        perror("open");
        return -1;
    }

    // TODO: read params from /sys/class/uio/uio0/maps/map0/addr, /sys/class/uio/uio0/maps/map0/offset, /sys/class/uio/uio0/maps/map0/size
    void *gpio = mmap(NULL, 65536, PROT_READ|PROT_WRITE, MAP_SHARED, fd, 0x0);

    reg_write(gpio, GPIO_TRI_OFFSET, 0xFFFFFFFF);
    reg_write(gpio, GPIO_GLOBAL_IRQ, 0x80000000);
    reg_write(gpio, GPIO_IRQ_CONTROL, 0x01);

    uint32_t reenable = 1;
    write(fd, &reenable, sizeof(reenable));

    uint32_t count;
    while(1)
    {
        int r = read(fd, &count, sizeof(count));
        if (r < 0)
        {
            perror("read");
            return -1;
        }

        printf("got interrupt: %u\n", count);
        printf("data: %08X\n", reg_read(gpio, GPIO_DATA_OFFSET));
        printf("irq status: %08X\n", reg_read(gpio, GPIO_IRQ_STATUS));
        reg_write(gpio, GPIO_IRQ_STATUS, 0x01);
        write(fd, &reenable, sizeof(reenable));
    }

    return 0;
}
