## Research

to open multiple HackRF devices we need `hackrf_device_list_t`:
```c
struct hackrf_device_list {
	char** serial_numbers;                      array of serial numbers;
	enum hackrf_usb_board_id* usb_board_ids;    ID of each board, based on USB product ID
	int* usb_device_index;                      USB device index, internal use only
	int devicecount;                            number of connected HackRF devices
	void** usb_devices;                         array of all usb devices (libusb_device**)
	int usb_devicecount;                        number of all usb devices
};

typedef struct hackrf_device_list hackrf_device_list_t;
```

we call `hackrf_device_list()` to get this structure:
```c
hackrf_device_list_t* device_list = hackrf_device_list();
```
