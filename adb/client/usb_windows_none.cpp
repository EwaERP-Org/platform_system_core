/*
 * Copyright (C) 2026 EWA ERP
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *      http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

// adb for Windows without USB support, for TCP connections only (EWA Desktop connects to its
// virtual machine over TCP). It needs neither AdbWinApi.dll/AdbWinUsbApi.dll nor libusb.
// Both USB backends behind client/usb_dispatch.cpp find no devices.

#include "client/usb.h"

#define ADB_NO_USB_INTERFACE(handle_ref_type)                                \
    void usb_init() {}                                                       \
    void usb_cleanup() {}                                                    \
    int usb_write(handle_ref_type, const void*, int) { return -1; }          \
    int usb_read(handle_ref_type, void*, int) { return -1; }                 \
    int usb_close(handle_ref_type) { return 0; }                             \
    void usb_reset(handle_ref_type) {}                                       \
    void usb_kick(handle_ref_type) {}                                        \
    size_t usb_get_max_packet_size(handle_ref_type) { return 0; }

namespace native {
ADB_NO_USB_INTERFACE(native::usb_handle*)
}  // namespace native

namespace libusb {
ADB_NO_USB_INTERFACE(libusb::usb_handle*)
}  // namespace libusb
