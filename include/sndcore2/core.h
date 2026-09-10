#pragma once
#include <wut.h>
#include <sndcore2/device.h>
#include "result.h"

/**
 * \defgroup sndcore2_core Core
 * \ingroup sndcore2
 *
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AXProfile AXProfile;
typedef struct AXInitParams AXInitParams;
typedef struct AXTransitionAudioBuffer AXTransitionAudioBuffer;
typedef struct AXTransitionAudioBufferDevice AXTransitionAudioBufferDevice;

typedef void (*AXFrameCallback)(void);

//! Renderer sample rate
typedef enum AX_INIT_RENDERER
{
   AX_INIT_RENDERER_32KHZ = 0,
   AX_INIT_RENDERER_48KHZ = 1,
} AX_INIT_RENDERER;
WUT_CHECK_SIZE(AX_INIT_RENDERER, 4);

typedef enum AX_INIT_PIPELINE
{
   AX_INIT_PIPELINE_SINGLE     = 0,
   AX_INIT_PIPELINE_FOUR_STAGE = 1,
} AX_INIT_PIPELINE;
WUT_CHECK_SIZE(AX_INIT_PIPELINE, 4);

//! Time to generate an audio frame
typedef enum AX_INIT_FRAME_LENGTH
{
   AX_INIT_FRAME_LENGTH_3MS = 0
} AX_INIT_FRAME_LENGTH;
WUT_CHECK_SIZE(AX_INIT_FRAME_LENGTH, 4);

struct AXProfile
{
   // Unknown
};

struct AXInitParams
{
   AX_INIT_RENDERER renderer;
   AX_INIT_FRAME_LENGTH frameLength;
   AX_INIT_PIPELINE pipeline;
};
WUT_CHECK_OFFSET(AXInitParams, 0x00, renderer);
WUT_CHECK_OFFSET(AXInitParams, 0x04, frameLength);
WUT_CHECK_OFFSET(AXInitParams, 0x08, pipeline);
WUT_CHECK_SIZE(AXInitParams, 0x0C);

struct WUT_PACKED AXTransitionAudioBufferDevice
{
   AXDeviceMode mode;
   float unk1;
   uint32_t unk2;
   BOOL enabled;
};
WUT_CHECK_SIZE(AXTransitionAudioBufferDevice, 0x10);

struct WUT_PACKED AXTransitionAudioBuffer
{
   uint32_t unk1;
   uint32_t unk2;
   uint32_t length;
   uint32_t loopPoint;
   void *audioBuffer;
   uint32_t audioBufferLen;
   AXTransitionAudioBufferDevice tv;
   AXTransitionAudioBufferDevice drc;
};
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x00, unk1);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x04, unk2);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x08, length);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x0C, loopPoint);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x10, audioBuffer);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x14, audioBufferLen);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x18, tv.mode);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x24, tv.enabled);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x28, drc.mode);
WUT_CHECK_OFFSET(AXTransitionAudioBuffer, 0x34, drc.enabled);
WUT_CHECK_SIZE(AXTransitionAudioBuffer, 0x38);

void
AXInit()
   WUT_DEPRECATED("AXInit is deprecated, use AXInitWithParams");

/**
 * Release AX library resources
 * Must be called from the same core that AXInit or AXInitWithParams was called
 * \sa AXInitWithParams
 * \sa AXInit
 */
void
AXQuit();


/**
 * Initialize AX library
 * \param params initialization parameters
 */
void
AXInitWithParams(const AXInitParams *params);

/**
 * Get whether AX has been initialized
 * \return
 */
BOOL
AXIsInit();

void
AXInitProfile(AXProfile *profile,
              uint32_t count);

uint32_t
AXGetSwapProfile(AXProfile *profile,
                 uint32_t count);

AXResult
AXSetDefaultMixerSelect(uint32_t unk0);

/**
 * Register a function to be called every AX frame.
 * Up to 64 may be set.
 * \param callback pointer to function to be called every frame
 * \return 0 - success
 * \return -14 - lock could not be acquired
 * \return -15 - too many callbacks registered
 * \return -17 - callback is NULL
 */
AXResult
AXRegisterAppFrameCallback(AXFrameCallback callback);

/**
 * Deregister a previously registered app frame callback.
 * \param callback pointer to function to be called every frame
 * \return 0 - success
 * \return -14 - lock could not be acquired
 * \return -16 - callback is not registered
 * \return -17 - callback is NULL
 */
AXResult
AXDeregisterAppFrameCallback(AXFrameCallback callback);

/**
 * Register a function to be called every AX frame.
 * Only 1 may be set.
 * \param callback pointer to function to be called every frame
 * \return previously set callback
 */
AXFrameCallback
AXRegisterFrameCallback(AXFrameCallback callback);

/**
 * Number of samples rendered per 3ms frame
 * \return renderer sample rate
 * \sa AXGetInputSamplesPerSec
 * \sa AXInitWithParams
 */
uint32_t
AXGetInputSamplesPerFrame();

/**
 * Get the renderer's sample rate, as set via \link AXInitWithParams \endlink
 * \return renderer sample rate
 * \sa AXInitWithParams
 * \sa AXGetInputSamplesPerFrame
 */
uint32_t
AXGetInputSamplesPerSec();

void
AXStartTransitionAudio();

void
AXSetUpTransitionAudio(AXTransitionAudioBuffer *buffer);

#ifdef __cplusplus
}
#endif

/** @} */
