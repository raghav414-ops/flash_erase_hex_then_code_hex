In-order to add usb function to .ioc file. 
Instructions:
-> In connectivity->USB_OTG_FS->set mode(Host_only)
-> In connectivity->USB_OTG_FS->set configuration(USB On The Go FS global interrupt)->enable.
-> In Middleware and Software packs->USB_HOST->set Class for FS IP(Mass Storage Host class)
-> In Middleware and Software packs->USB_HOST->configuration->NO_SW_VBUS_DRIVE_FS->enable
->FATFS->MODE(USB Disk)
->FATFS->configuration->USE_LFN->Enable with dynamic working buffer on the heap
->FATFS->configuration->FS_EXFAT->Enabled

Project Manager
->minimum heap_size->0x1000
->minimum stack_size->0x1000

clock configuration
HSE->25MHZ
USB_PORT->48MHz
