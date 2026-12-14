#pragma once
#include <wut.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "uhs_usbspec.h"

typedef struct UhsInterfaceFilter UhsInterfaceFilter;
typedef struct UhsInterfaceProfile UhsInterfaceProfile;
typedef struct UhsEndpointDescriptor UhsEndpointDescriptor;
typedef struct UhsHandle UhsHandle;
typedef struct UhsConfig UhsConfig;
typedef struct UhsIsocPacket UhsIsocPacket;
typedef struct UhsIsocTransfer UhsIsocTransfer;

/* Determines which interface parameters to check */
#define MATCH_ANY          0x000
#define MATCH_DEV_VID      0x001
#define MATCH_DEV_PID      0x002
#define MATCH_DEV_CLASS    0x010
#define MATCH_DEV_SUBCLASS 0x020
#define MATCH_DEV_PROTOCOL 0x040
#define MATCH_IF_CLASS     0x080
#define MATCH_IF_SUBCLASS  0x100
#define MATCH_IF_PROTOCOL  0x200

typedef enum UHSStatus
{
   UHS_STATUS_OK                   = 0,
   UHS_STATUS_HANDLE_INVALID_ARGS  = 0xffdefffd,
   UHS_STATUS_HANDLE_INVALID_STATE = 0xffdefffc,
   /* No free IPC buffer left in UhsConfig::buffer */
   UHS_STATUS_NO_IPC_BUFFER        = 0xffdefffb,
} UHSStatus;

typedef enum UHSHandleState
{
   UHS_HANDLE_STATE_INIT    = 0x00,
   UHS_HANDLE_STATE_OPENING = 0x01,
   UHS_HANDLE_STATE_OPENED  = 0x02,
   UHS_HANDLE_STATE_CLOSING = 0x03,
   UHS_HANDLE_STATE_CLOSED  = 0x04,
   UHS_HANDLE_STATE_ERROR   = 0x05,
} UHSHandleState;

/* Minimum size of UhsConfig::buffer. It is split into 0x454 byte
 * blocks and every pending async request uses one, so a larger buffer provides
 * more of them. IOSU might have its own limit on pending requests. */
#define UHS_CONFIG_BUFFER_SIZE 0x137f

struct WUT_PACKED UhsConfig
{
   uint32_t controller_num;
   /* buffer aligned by 0x40 with a size of at least UHS_CONFIG_BUFFER_SIZE */
   void *buffer;
   uint32_t buffer_size;
};
WUT_CHECK_OFFSET(UhsConfig, 0x00, controller_num);
WUT_CHECK_OFFSET(UhsConfig, 0x04, buffer);
WUT_CHECK_OFFSET(UhsConfig, 0x08, buffer_size);
WUT_CHECK_SIZE(UhsConfig, 0x0C);

struct WUT_PACKED UhsHandle
{
   UHSHandleState state;
   void *ipc_buffer;
   uint32_t event_id; /* id of the last received event, 0xFFFFFFFF after init */
   uint32_t handle;
   UhsConfig *config;
   uint32_t event_response; /* sent to IOSU when waiting for the next event */
};
WUT_CHECK_OFFSET(UhsHandle, 0x00, state);
WUT_CHECK_OFFSET(UhsHandle, 0x04, ipc_buffer);
WUT_CHECK_OFFSET(UhsHandle, 0x08, event_id);
WUT_CHECK_OFFSET(UhsHandle, 0x0C, handle);
WUT_CHECK_OFFSET(UhsHandle, 0x10, config);
WUT_CHECK_OFFSET(UhsHandle, 0x14, event_response);
WUT_CHECK_SIZE(UhsHandle, 0x18);

/* Endpoint transfer directions */
#define ENDPOINT_TRANSFER_OUT 1
#define ENDPOINT_TRANSFER_IN  2

/* Timeouts are in microseconds. Requests which time out return 0xffdeffc5.
 * Special timeout values: */
#define TIMEOUT_NONE          -1

/* Interface filter */
struct WUT_PACKED UhsInterfaceFilter
{
   uint16_t match_params; /* Bitmask of above flags */
   uint16_t vid;          /* Vendor ID */
   uint16_t pid;          /* Product ID */
   WUT_UNKNOWN_BYTES(4);  /* Possibly a bcdDevice range (low, high) */
   uint8_t dev_class;    /* Device class */
   uint8_t dev_subclass; /* Device subclass */
   uint8_t dev_protocol; /* Device protocol */
   uint8_t if_class;     /* Interface class */
   uint8_t if_subclass;  /* Interface subclass */
   uint8_t if_protocol;  /* Interface protocol */
};
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x00, match_params);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x02, vid);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x04, pid);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0A, dev_class);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0B, dev_subclass);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0C, dev_protocol);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0D, if_class);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0E, if_subclass);
WUT_CHECK_OFFSET(UhsInterfaceFilter, 0x0F, if_protocol);
WUT_CHECK_SIZE(UhsInterfaceFilter, 0x10);


/* Interface profile */
struct WUT_PACKED UhsEndpointDescriptor
{
   uint8_t bLength;
   uint8_t bDescriptorType;
   uint8_t bEndpointAddress;
   uint8_t bmAttributes;
   uint16_t wMaxPacketSize;
   uint8_t bInterval;
   WUT_UNKNOWN_BYTES(0x2);
};
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x00, bLength);
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x01, bDescriptorType);
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x02, bEndpointAddress);
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x03, bmAttributes);
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x04, wMaxPacketSize);
WUT_CHECK_OFFSET(UhsEndpointDescriptor, 0x06, bInterval);
WUT_CHECK_SIZE(UhsEndpointDescriptor, 0x09);

/* Interface profile */
struct WUT_PACKED UhsInterfaceProfile
{
   uint32_t if_handle;
   WUT_UNKNOWN_BYTES(0x24);
   UhsDeviceDescriptor dev_desc;
   UhsConfigDescriptor cfg_desc;
   UhsInterfaceDescriptor if_desc;
   UhsEndpointDescriptor in_endpoints[16];
   UhsEndpointDescriptor out_endpoints[16];
};
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0x00, if_handle);
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0x28, dev_desc);
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0x3A, cfg_desc);
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0x43, if_desc);
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0x4c, in_endpoints);
WUT_CHECK_OFFSET(UhsInterfaceProfile, 0xdc, out_endpoints);
WUT_CHECK_SIZE(UhsInterfaceProfile, 0x16C);

#define UHS_MAX_ISOC_PACKETS 32

struct WUT_PACKED UhsIsocPacket
{
   uint32_t length;        /* Requested length */
   int32_t status;         /* Result: 0 or a negative error code. actual_length is
                            * also valid for 0xffdeffe1 */
   uint32_t actual_length; /* Result: number of transferred bytes */
};
WUT_CHECK_OFFSET(UhsIsocPacket, 0x00, length);
WUT_CHECK_OFFSET(UhsIsocPacket, 0x04, status);
WUT_CHECK_OFFSET(UhsIsocPacket, 0x08, actual_length);
WUT_CHECK_SIZE(UhsIsocPacket, 0x0C);

/* Isochronous transfer */
struct WUT_PACKED UhsIsocTransfer
{
   uint32_t num_packets; /* 1 to UHS_MAX_ISOC_PACKETS */
   void *buffer; /* should be aligned to 0x1000, see UhsSubmitIsocRequest */
   uint32_t buffer_size;
   UhsIsocPacket packets[UHS_MAX_ISOC_PACKETS];
};
WUT_CHECK_OFFSET(UhsIsocTransfer, 0x00, num_packets);
WUT_CHECK_OFFSET(UhsIsocTransfer, 0x04, buffer);
WUT_CHECK_OFFSET(UhsIsocTransfer, 0x08, buffer_size);
WUT_CHECK_OFFSET(UhsIsocTransfer, 0x0C, packets);
WUT_CHECK_SIZE(UhsIsocTransfer, 0x18C);

typedef enum UHSAdminDevType
{
   UHS_ADMIN_DEV_RESET   = 0x01,
   UHS_ADMIN_DEV_FREEZE  = 0x02,
   UHS_ADMIN_DEV_SUSPEND = 0x03,
   UHS_ADMIN_DEV_RESUME  = 0x04,
   UHS_ADMIN_DEV_DESTROY = 0x05,
} UHSAdminDevType;

typedef enum UHSAdminEpType
{
   UHS_ADMIN_EP_ENABLE       = 0x01,
   UHS_ADMIN_EP_DISABLE      = 0x02,
   UHS_ADMIN_EP_CANCEL       = 0x03,
   UHS_ADMIN_EP_CANCEL_RESET = 0x04,
} UHSAdminEpType;

/* Open a specific controller under /dev/uhs */
UHSStatus
UhsClientOpen(UhsHandle *handle,
              UhsConfig *config);

UHSStatus
UhsClientClose(UhsHandle *handle);

typedef void (*UHSDrvRegCallback)(void *context, UhsInterfaceProfile *profile);

/* Register a USB class driver */
UHSStatus
UhsClassDrvReg(UhsHandle *handle,
               UhsInterfaceFilter *filter,
               void *context,
               UHSDrvRegCallback callback);

UHSStatus
UhsClassDrvUnReg(UhsHandle *handle,
                 uint32_t drv_handle);

/* Get the configuration descriptor including all interfaces and endpoints.
 * IOSU converts wTotalLength and wMaxPacketSize to big-endian, class-specific
 * descriptors are left in little-endian. */
UHSStatus
UhsGetFullConfigDescriptor(UhsHandle *handle,
                           uint32_t if_handle,
                           void *data,
                           uint32_t size);

UHSStatus
UhsGetDescriptorString(UhsHandle *handle,
                       uint32_t if_handle,
                       uint8_t string_index,
                       BOOL as_unicode,
                       void *data,
                       uint32_t size);

/* Determine which USB device interfaces are plugged in and available */
UHSStatus
UhsQueryInterfaces(UhsHandle *handle,
                   UhsInterfaceFilter *filter,
                   UhsInterfaceProfile *profiles,
                   int32_t max_profiles);


/* event is 4 when the device was unplugged, 1 and 2 also exist but their meaning
 * is unknown */
typedef void (*UhsAcquireInterfaceCallback)(void *context, int32_t if_handle, int32_t event);

/* Acquire a USB device interface for use.
 * The callback is not called when the acquire completes, but for later events
 * like unplugging the device. This requires a class driver registered with
 * UhsClassDrvReg on the same handle, as that starts the event handling. */
UHSStatus
UhsAcquireInterface(UhsHandle *handle,
                    uint32_t if_handle,
                    void *context,
                    UhsAcquireInterfaceCallback callback);

/* Release a currently-held USB device interface */
UHSStatus
UhsReleaseInterface(UhsHandle *handle,
                    uint32_t if_handle,
                    bool no_reacquire);

/* Select an alternate setting of an interface */
UHSStatus
UhsSetInterface(UhsHandle *handle,
                uint32_t if_handle,
                uint8_t alternate_setting);

/* Get the profile of an interface, which must have been acquired */
UHSStatus
UhsGetInterface(UhsHandle *handle,
                uint32_t if_handle,
                UhsInterfaceProfile *profile);

/* Get the profile of an alternate setting of an interface, which must have been
 * acquired */
UHSStatus
UhsGetAlternateInterface(UhsHandle *handle,
                         uint32_t if_handle,
                         uint8_t alternate_setting,
                         UhsInterfaceProfile *profile);

/* Get the current USB frame number, which increases every millisecond and wraps
 * around to 0 after 511.
 * The interface must have been acquired. */
UHSStatus
UhsGetCurrentFrame(UhsHandle *handle,
                   uint32_t if_handle,
                   uint32_t *frame);

/* Administer a USB device */
UHSStatus
UhsAdministerDevice(UhsHandle *handle,
                    uint32_t if_handle,
                    UHSAdminDevType type,
                    int32_t arg3);

UHSStatus
UhsAdministerEndpoint(UhsHandle *handle,
                      uint32_t if_handle,
                      UHSAdminEpType type,
                      uint32_t endpointMask,
                      uint32_t max_pending_requests,
                      uint32_t max_request_size);

/* Same as UhsAdministerEndpoint, which passes 0 for opt.
 * The meaning of opt is unknown. */
UHSStatus
UhsAdministerEndpointOpt(UhsHandle *handle,
                         uint32_t if_handle,
                         UHSAdminEpType type,
                         uint32_t endpointMask,
                         uint32_t max_pending_requests,
                         uint32_t max_request_size,
                         uint32_t opt);

UHSStatus
UhsClearEndpointHalt(UhsHandle *handle,
                     uint32_t if_handle,
                     uint32_t endpoint,
                     int32_t direction);

/* Submit a control request to endpoint 0 */
UHSStatus
UhsSubmitControlRequest(UhsHandle *handle,
                        uint32_t if_handle,
                        void *buffer,
                        uint8_t bRequest,
                        uint8_t bmRequestType,
                        uint16_t wValue,
                        uint16_t wIndex,
                        uint16_t wLength,
                        int32_t timeout);

/* result is the number of transferred bytes or a negative error code,
 * bytes is the same but 0 on error */
typedef void (*UhsControlRequestCallback)(void *context,
                                          int32_t result,
                                          uint32_t if_handle,
                                          uint8_t bRequest,
                                          uint8_t bmRequestType,
                                          uint16_t wValue,
                                          uint16_t wIndex,
                                          void *buffer,
                                          int32_t bytes);

/* Submit a control request to endpoint 0 without waiting for it.
 * callback must not be NULL. */
UHSStatus
UhsSubmitControlRequestAsync(UhsHandle *handle,
                             uint32_t if_handle,
                             void *buffer,
                             uint8_t bRequest,
                             uint8_t bmRequestType,
                             uint16_t wValue,
                             uint16_t wIndex,
                             uint16_t wLength,
                             void *context,
                             UhsControlRequestCallback callback);

/* Used for bulk and interrupt requests.
 * result is the number of transferred bytes or a negative error code,
 * bytes is the same but 0 on error */
typedef void (*UhsRequestCallback)(void *context,
                                   int32_t result,
                                   uint32_t if_handle,
                                   int32_t endpoint,
                                   int32_t direction,
                                   void *buffer,
                                   int32_t bytes);

/* Submit a bulk request to an endpoint */
UHSStatus
UhsSubmitBulkRequest(UhsHandle *handle,
                     uint32_t if_handle,
                     uint8_t endpoint,
                     int32_t direction,
                     void *buffer,
                     int32_t length,
                     int32_t timeout);

/* Submit a bulk request to an endpoint without waiting for it.
 * callback must not be NULL. */
UHSStatus
UhsSubmitBulkRequestAsync(UhsHandle *handle,
                          uint32_t if_handle,
                          uint8_t endpoint,
                          int32_t direction,
                          void *buffer,
                          int32_t length,
                          void *context,
                          UhsRequestCallback callback);

/* Submit an interrupt request to an endpoint */
UHSStatus
UhsSubmitInterruptRequest(UhsHandle *handle,
                          uint32_t if_handle,
                          uint8_t endpoint,
                          int32_t direction,
                          void *buffer,
                          int32_t length,
                          int32_t timeout);

/* Submit an interrupt request to an endpoint without waiting for it.
 * callback must not be NULL. */
UHSStatus
UhsSubmitInterruptRequestAsync(UhsHandle *handle,
                               uint32_t if_handle,
                               uint8_t endpoint,
                               int32_t direction,
                               void *buffer,
                               int32_t length,
                               void *context,
                               UhsRequestCallback callback);

/* Submit an isochronous request to an endpoint.
 * start_frame is the USB frame number of the first packet, usb_mic.rpl starts 8
 * frames after UhsGetCurrentFrame. It does not have to be wrapped at 512.
 * The meaning of unk is unknown, usb_mic.rpl always passes 0.
 * Once the request was sent to IOSU transfer->packets is overwritten with the
 * results, even if it failed.
 *
 * WARNING: Only tested with a high speed device sending 8 packets per frame:
 * - Align transfer->buffer to 0x1000. In all 5 test runs with a buffer which was
 *   not, the console froze when the HOME button was pressed later, even though
 *   all requests had completed and the client was closed. It did not happen in
 *   the 3 runs with only aligned buffers (up to 500 requests).
 * - About one packet per frame, usually the last one, is reported as received
 *   although its data was never written to the buffer, aligned or not.
 * The cause of both is unknown. usb_mic.rpl seems to be made for devices with
 * one packet per frame, which is untested. */
UHSStatus
UhsSubmitIsocRequest(UhsHandle *handle,
                     uint32_t if_handle,
                     uint8_t endpoint,
                     int32_t direction,
                     uint32_t start_frame,
                     uint32_t unk,
                     UhsIsocTransfer *transfer,
                     int32_t timeout);

/* packets contains the results and is only valid during the callback */
typedef void (*UhsIsocRequestCallback)(void *context,
                                       int32_t result,
                                       uint32_t if_handle,
                                       int32_t endpoint,
                                       int32_t direction,
                                       void *buffer,
                                       uint32_t num_packets,
                                       UhsIsocPacket *packets);

/* Submit an isochronous request to an endpoint without waiting for it.
 * See UhsSubmitIsocRequest for a warning, start_frame and unk. transfer is not
 * updated, the results are only passed to the callback. callback must not be
 * NULL. */
UHSStatus
UhsSubmitIsocRequestAsync(UhsHandle *handle,
                          uint32_t if_handle,
                          uint8_t endpoint,
                          int32_t direction,
                          uint32_t start_frame,
                          uint32_t unk,
                          UhsIsocTransfer *transfer,
                          void *context,
                          UhsIsocRequestCallback callback);

static inline uint32_t
UHSEndpointDirIsIn(UhsEndpointDescriptor *endpoint_descriptor)
{
   return ((endpoint_descriptor->bEndpointAddress & 0x80) == 0x80);
}

static inline uint32_t
UHSEndpointGetNum(UhsEndpointDescriptor *endpoint_descriptor)
{
   return (endpoint_descriptor->bEndpointAddress & 0x0F);
}

static inline uint32_t
UHSEndpointGetMask(UhsEndpointDescriptor *endpoint_descriptor)
{
   uint32_t endpoint_mask;

   if (UHSEndpointDirIsIn(endpoint_descriptor)) {
      endpoint_mask = (1 << (UHSEndpointGetNum(endpoint_descriptor) + 16));
   } else {
      endpoint_mask = (1 << UHSEndpointGetNum(endpoint_descriptor));
   }
   return endpoint_mask;
}

#ifdef __cplusplus
}
#endif

/** @} */