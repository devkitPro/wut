#pragma once
#include <wut.h>
#include "result.h"

/**
 * \defgroup sndcore2_device Device
 * \ingroup sndcore2
 *
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

#define AX_AUX_BUS_COUNT 3

typedef void (*AXDeviceFinalMixCallback)(void *);
typedef void (*AXAuxCallback)(void *, void *);

//! A value from enum AX_DEVICE_MODE.
typedef uint32_t AXDeviceMode;

//! A value from enum AX_DEVICE_TYPE.
typedef uint32_t AXDeviceType;

enum AX_DEVICE_MODE
{
   AX_DEVICE_MODE_STEREO = 0
};

enum AX_DEVICE_TYPE
{
   //! TV
   AX_DEVICE_TYPE_TV         = 0,
   //! Wii U Gamepad
   AX_DEVICE_TYPE_DRC        = 1,
   //! Wii Remote
   AX_DEVICE_TYPE_CONTROLLER = 2,
};

AXResult
AXGetDeviceMode(AXDeviceType type,
                AXDeviceMode *mode);

AXResult
AXGetDeviceFinalMixCallback(AXDeviceType type,
                            AXDeviceFinalMixCallback *func);

AXResult
AXRegisterDeviceFinalMixCallback(AXDeviceType type,
                                 AXDeviceFinalMixCallback func);

AXResult
AXGetAuxCallback(AXDeviceType type,
                 uint32_t unk0,
                 uint32_t unk1,
                 AXAuxCallback *callback,
                 void **userData);

AXResult
AXRegisterAuxCallback(AXDeviceType type,
                      uint32_t unk0,
                      uint32_t unk1,
                      AXAuxCallback callback,
                      void *userData);

AXResult
AXSetDeviceLinearUpsampler(AXDeviceType type,
                           uint32_t unk0,
                           uint32_t unk1);

AXResult
AXSetDeviceCompressor(AXDeviceType type,
                      uint32_t unk0);

AXResult
AXSetDeviceUpsampleStage(AXDeviceType type,
                         BOOL postFinalMix);

AXResult
AXSetDeviceVolume(AXDeviceType type,
                  uint32_t id,
                  uint16_t volume);

/**
 * Set the volume of an auxiliary bus
 * \param device device type
 * \param deviceIndex device index
 * \param auxBus auxiliary bus index
 * \param volume device volume
 * \return 0 - success
 * \return -5 - invalid bus
 * \note Aux bus audio will only play if Aux callback is set
 * \see AXRegisterAuxCallback
 */
int32_t
AXSetAuxReturnVolume(
   enum AX_DEVICE_TYPE device,
   uint32_t deviceIndex,
   uint32_t auxBus,
   uint16_t volume);

#ifdef __cplusplus
}
#endif

/** @} */
