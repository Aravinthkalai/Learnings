# stm32_bootloader
Custom bootloader developement nucleo-h533re board


Description:
============
This project contains three main folders called application, bootloader and Hostapp
Application : The actual application, simple print and led blink only enabled for now
Bootloader : The booting sequence is implemented, if the user presses the button on 
board powering stage it will jump to OTA update mode and it will wait for the application 
chanks to flash it on the appropriate application flash area once the flashing is done
the bootloader will execute the few testing on the flashed firmware once test passed 
it will jump to the application
HostApp:
HostApp repository has a code which splits the target application binary files into smaller
chunks and flash it via com port(serial port) by using R232 libirary

Total Flash memory : 512kb 

![Alt text for the image](Documents/Pictures/512kb_flash_bank_organization.png "512kb_flash_bank_organization")

Application starting addresss : 0x08010000 Allocated 64kb
Bootloader starting address : 0x08000000 allocatted 64kb 

Application flash range for 64kb : 

APP_START_ADDR   0x08010000 //0 to
APP_END_ADDR     0x0801FFFFU //64kb
application size= (0x0801FFFF - 0x08010000)
application size= 0xFFFF (64kb)

if need to increase the size edit the linker script (STM32H533RETX_FLASH.ld) as like below
/* Memories definition */
MEMORY
{
  RAM    (xrw)    : ORIGIN = 0x20000000,   LENGTH = 272K
  FLASH    (rx)    : ORIGIN = 0x08010000,   LENGTH = 64K --> desired size should not exceed to 448kb (512kb - 64k (bootloader))
}

SRAM size 
==========
![Alt text for the image](Documents/Pictures/SRAM_size.png "512kb_flash_bank_organization")


