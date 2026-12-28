#pragma once
#include <wut.h>
#include "device.h"
#include "result.h"

/**
 * \defgroup sndcore2_voice Voice
 * \ingroup sndcore2
 *
 * @{
 */

//! Maximum valid priority for acquisition
#define AX_VOICE_PRIORITY_MAX   31
//! Minimum valid priority for acquisition
#define AX_VOICE_PRIORITY_MIN   1
//! Priority of voice that has been freed
#define AX_VOICE_PRIORITY_FREED 0

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AXVoice AXVoice;
typedef struct AXVoiceAdpcmLoopData AXVoiceAdpcmLoopData;
typedef struct AXVoiceAdpcm AXVoiceAdpcm;
typedef struct AXVoiceDeviceBusMixData AXVoiceDeviceBusMixData;
typedef struct AXVoiceDeviceMixData AXVoiceDeviceMixData;
typedef struct AXVoiceLink AXVoiceLink;
typedef struct AXVoiceOffsets AXVoiceOffsets;
typedef struct AXVoiceSrc AXVoiceSrc;
typedef struct AXVoiceVeData AXVoiceVeData;

typedef struct AXVoiceDRCBusMixData AXVoiceDRCBusMixData;
typedef struct AXVoiceDRCMixData AXVoiceDRCMixData;
typedef struct AXVoiceRmtBusMix AXVoiceRmtBusMix;
typedef struct AXVoiceRmtMixData AXVoiceRmtMixData;
typedef struct AXVoiceTVStereoBusMix AXVoiceTVStereoBusMix;
typedef struct AXVoiceTVQuadBusMix AXVoiceTVQuadBusMix;
typedef union AXVoiceTVMixData AXVoiceTVMixData;

//! A value from enum AX_VOICE_FORMAT.
typedef uint16_t AXVoiceFormat;

//! A value from enum AX_VOICE_LOOP.
typedef uint16_t AXVoiceLoop;

//! A value from enum AX_VOICE_SRC_TYPE.
typedef uint32_t AXVoiceSrcType;

//! A value from enum AX_VOICE_STATE.
typedef uint32_t AXVoiceState;

//! A value from enum AX_VOICE_RENDERER.
typedef uint32_t AXVoiceRenderer;

//! A value from enum AX_VOICE_RATIO_RESULT.
typedef int32_t AXVoiceSrcRatioResult;

//! A value from enum AX_VOICE_TYPE.
typedef uint32_t AXVoiceType;

typedef void (*AXVoiceCallbackFn)(AXVoice *);
typedef void (*AXVoiceCallbackExFn)(AXVoice *, void *userData, uint32_t dropReason);

//! Sample format
enum AX_VOICE_FORMAT
{
   AX_VOICE_FORMAT_ADPCM  = 0,
   AX_VOICE_FORMAT_LPCM16 = 10,
   AX_VOICE_FORMAT_LPCM8  = 25,
};

enum AX_VOICE_LOOP
{
   AX_VOICE_LOOP_DISABLED = 0,
   AX_VOICE_LOOP_ENABLED  = 1,
};

enum AX_VOICE_RENDERER
{
   AX_VOICE_RENDERER_DSP  = 0,
   AX_VOICE_RENDERER_CPU  = 1,
   AX_VOICE_RENDERER_AUTO = 2,
};

enum AX_VOICE_RATIO_RESULT
{
   AX_VOICE_RATIO_RESULT_SUCCESS                = 0,
   AX_VOICE_RATIO_RESULT_LESS_THAN_ZERO         = -1,
   AX_VOICE_RATIO_RESULT_GREATER_THAN_SOMETHING = -2,
};

enum AX_VOICE_SRC_TYPE
{
   AX_VOICE_SRC_TYPE_NONE   = 0,
   AX_VOICE_SRC_TYPE_LINEAR = 1,
   AX_VOICE_SRC_TYPE_UNK0   = 2,
   AX_VOICE_SRC_TYPE_UNK1   = 3,
   AX_VOICE_SRC_TYPE_UNK2   = 4,
};

enum AX_VOICE_STATE
{
   AX_VOICE_STATE_STOPPED = 0,
   AX_VOICE_STATE_PLAYING = 1,
};

enum AX_VOICE_TYPE
{
   // Unknown
   AX_VOICE_TYPE_UNKNOWN
};

struct AXVoiceLink
{
   AXVoice *next;
   AXVoice *prev;
};
WUT_CHECK_OFFSET(AXVoiceLink, 0x0, next);
WUT_CHECK_OFFSET(AXVoiceLink, 0x4, prev);
WUT_CHECK_SIZE(AXVoiceLink, 0x8);

struct AXVoiceOffsets
{
   //! Sample type
   AXVoiceFormat dataType;
   //! Enables looping
   AXVoiceLoop loopingEnabled;
   //! Sample offset to start looping from after end is reached
   uint32_t loopOffset;
   //! Offset of the last sample to be played
   uint32_t endOffset;
   //! Offset of sample currently being played
   uint32_t currentOffset;
   //! Pointer to the start of a sample buffer
   const void *data;
};
WUT_CHECK_OFFSET(AXVoiceOffsets, 0x0, dataType);
WUT_CHECK_OFFSET(AXVoiceOffsets, 0x2, loopingEnabled);
WUT_CHECK_OFFSET(AXVoiceOffsets, 0x4, loopOffset);
WUT_CHECK_OFFSET(AXVoiceOffsets, 0x8, endOffset);
WUT_CHECK_OFFSET(AXVoiceOffsets, 0xc, currentOffset);
WUT_CHECK_OFFSET(AXVoiceOffsets, 0x10, data);
WUT_CHECK_SIZE(AXVoiceOffsets, 0x14);

struct AXVoice
{
   //! The index of this voice out of the total voices
   uint32_t index;

   //! Current play state of this voice
   AXVoiceState state;

   //! Current volume of this voice
   uint32_t volume;

   //! The renderer to use for this voice
   AXVoiceRenderer renderer;

   //! this is a link used in the stack, we do this in host-memory currently
   AXVoiceLink link;

   //! A link to the next callback to invoke
   AXVoice *cbNext;

   //! The priority of this voice used for force-acquiring a voice
   uint32_t priority;

   //! The callback to call if this is force-freed by another acquire
   AXVoiceCallbackFn callback;

   //! The user context to send to the callbacks
   void *userContext;

   //! A bitfield representing different things needing to be synced.
   uint32_t syncBits;

   WUT_UNKNOWN_BYTES(0x8);

   //! The current offset data!
   AXVoiceOffsets offsets;

   //! An extended version of the callback above
   AXVoiceCallbackExFn callbackEx;

   //! The reason for the callback being invoked
   uint32_t callbackReason;

   float unk0;
   float unk1;
};
WUT_CHECK_OFFSET(AXVoice, 0x0, index);
WUT_CHECK_OFFSET(AXVoice, 0x4, state);
WUT_CHECK_OFFSET(AXVoice, 0x8, volume);
WUT_CHECK_OFFSET(AXVoice, 0xc, renderer);
WUT_CHECK_OFFSET(AXVoice, 0x10, link);
WUT_CHECK_OFFSET(AXVoice, 0x18, cbNext);
WUT_CHECK_OFFSET(AXVoice, 0x1c, priority);
WUT_CHECK_OFFSET(AXVoice, 0x20, callback);
WUT_CHECK_OFFSET(AXVoice, 0x24, userContext);
WUT_CHECK_OFFSET(AXVoice, 0x28, syncBits);
WUT_CHECK_OFFSET(AXVoice, 0x34, offsets);
WUT_CHECK_OFFSET(AXVoice, 0x48, callbackEx);
WUT_CHECK_OFFSET(AXVoice, 0x4c, callbackReason);
WUT_CHECK_OFFSET(AXVoice, 0x50, unk0);
WUT_CHECK_OFFSET(AXVoice, 0x54, unk1);
WUT_CHECK_SIZE(AXVoice, 0x58);

struct AXVoiceDeviceBusMixData
{
   uint16_t volume;
   int16_t delta;
};
WUT_CHECK_OFFSET(AXVoiceDeviceBusMixData, 0x0, volume);
WUT_CHECK_OFFSET(AXVoiceDeviceBusMixData, 0x2, delta);
WUT_CHECK_SIZE(AXVoiceDeviceBusMixData, 0x4);

struct AXVoiceDeviceMixData
{
   AXVoiceDeviceBusMixData bus[4];
};
WUT_CHECK_OFFSET(AXVoiceDeviceMixData, 0x0, bus);
WUT_CHECK_SIZE(AXVoiceDeviceMixData, 0x10);

struct AXVoiceDRCBusMixData
{
   AXVoiceDeviceBusMixData left;
   AXVoiceDeviceBusMixData right;
};
WUT_CHECK_SIZE(AXVoiceDRCBusMixData, 0x08);

struct AXVoiceDRCMixData
{
   AXVoiceDRCBusMixData mainBus;
   AXVoiceDRCBusMixData auxBus;
};
WUT_CHECK_SIZE(AXVoiceDRCMixData, 0x10);

struct AXVoiceRmtBusMix
{
   AXVoiceDeviceBusMixData mainBus;
   AXVoiceDeviceBusMixData auxBus;
};
WUT_CHECK_SIZE(AXVoiceRmtBusMix, 0x08);

struct AXVoiceRmtMixData
{
   AXVoiceRmtBusMix rmt[4];
};
WUT_CHECK_SIZE(AXVoiceRmtMixData, 0x20);

struct AXVoiceTVStereoBusMix
{
   AXVoiceDeviceBusMixData left;
   AXVoiceDeviceBusMixData right;
};
WUT_CHECK_SIZE(AXVoiceTVStereoBusMix, 0x08);

struct AXVoiceTVQuadBusMix
{
   AXVoiceDeviceBusMixData channels[4];
};
WUT_CHECK_SIZE(AXVoiceTVQuadBusMix, 0x10);

union AXVoiceTVMixData
{
   //! When device mode is stereo, see \link AXGetDeviceMode \endlink
   AXVoiceTVStereoBusMix stereoBuses[4];
   //! When device mode is anything other than stereo
   AXVoiceTVQuadBusMix quadBuses[3];
};

WUT_CHECK_OFFSET(AXVoiceTVMixData, 0x00, stereoBuses);
WUT_CHECK_OFFSET(AXVoiceTVMixData, 0x00, quadBuses);
WUT_CHECK_SIZE(AXVoiceTVMixData, 0x30);

struct AXVoiceVeData
{
   //! Volume
   uint16_t volume;
   //! Change in volume between each sample
   int16_t delta;
};
WUT_CHECK_OFFSET(AXVoiceVeData, 0x0, volume);
WUT_CHECK_OFFSET(AXVoiceVeData, 0x2, delta);
WUT_CHECK_SIZE(AXVoiceVeData, 0x4);

struct AXVoiceAdpcmLoopData
{
   uint16_t predScale;
   int16_t prevSample[2];
};
WUT_CHECK_OFFSET(AXVoiceAdpcmLoopData, 0x0, predScale);
WUT_CHECK_OFFSET(AXVoiceAdpcmLoopData, 0x2, prevSample);
WUT_CHECK_SIZE(AXVoiceAdpcmLoopData, 0x6);

struct AXVoiceAdpcm
{
   int16_t coefficients[16];
   uint16_t gain;
   uint16_t predScale;
   int16_t prevSample[2];
};
WUT_CHECK_OFFSET(AXVoiceAdpcm, 0x0, coefficients);
WUT_CHECK_OFFSET(AXVoiceAdpcm, 0x20, gain);
WUT_CHECK_OFFSET(AXVoiceAdpcm, 0x22, predScale);
WUT_CHECK_OFFSET(AXVoiceAdpcm, 0x24, prevSample);
WUT_CHECK_SIZE(AXVoiceAdpcm, 0x28);

/**
 * AXVoice Sample Rate Converter
 */
struct WUT_PACKED AXVoiceSrc
{
   //! Playback rate, fixed 16.16
   uint32_t ratio;

   //! Used by the resampler, fixed 0.16
   uint16_t currentOffsetFrac;
   int16_t lastSample[4];
};
WUT_CHECK_OFFSET(AXVoiceSrc, 0x0, ratio);
WUT_CHECK_OFFSET(AXVoiceSrc, 0x4, currentOffsetFrac);
WUT_CHECK_OFFSET(AXVoiceSrc, 0x6, lastSample);
WUT_CHECK_SIZE(AXVoiceSrc, 0xe);


/**
 * Get the maximum number of voices, default is 96
 * \return maximum number of voices
 */
uint32_t
AXGetMaxVoices();

/**
 * Free the provided voice and its associated resources
 * \see AXAcquireVoice
 * \see AXAcquireVoiceEx
 */
void
AXFreeVoice(AXVoice *voice);

/**
 * Obtain a voice through which audio may be played
 * \param priority voices with lower priorities are dropped first
 * \param callback function called when voice is dropped
 * \param userData arbitrary data (not passed to callback)
 * \return a voice on success, or NULL on failure
 * \see AXAcquireVoiceEx
 * \see AXFreeVoice
 */
AXVoice *
AXAcquireVoice(uint32_t priority,
               AXVoiceCallbackFn callback,
               void *userData)
   WUT_FREED_BY(AXFreeVoice, 1);

/**
 * Obtain a voice through which audio may be played
 * \param priority voices with lower priorities are dropped first
 * \param callback function called when voice is dropped
 * \param userData arbitrary data to be passed to the callback
 * \return a voice, on success, or NULL on failure
 * \see AXAcquireVoice
 * \see AXFreeVoice
 */
AXVoice *
AXAcquireVoiceEx(uint32_t priority,
                 AXVoiceCallbackExFn callback,
                 void *userData)
   WUT_FREED_BY(AXFreeVoice, 1);

int32_t
AXVoiceBegin(AXVoice *v);

int32_t
AXVoiceEnd(AXVoice *v);

/**
 * Set the data and sample offsets for a voice
 */
void
AXSetVoiceOffsets(AXVoice *voice,
                  const AXVoiceOffsets *offsets);

/**
 * Get the data and sample offsets for a voice
 */
void
AXGetVoiceOffsets(AXVoice *voice,
                  AXVoiceOffsets *offsets);

/**
 * Check whether samples will be in the same region of physical memory
 * according to the offsets provided
 */
BOOL
AXCheckVoiceOffsets(const AXVoiceOffsets *offsets);

/**
 * Get voice current offset and change sample data
 * \param samples pointer to new sample data
 * \return current offset
 */
uint32_t
AXGetVoiceCurrentOffsetEx(AXVoice *voice,
                          const void *samples);

/**
 * Set voice current offset
 * \param offset new offset
 */
void
AXSetVoiceCurrentOffset(AXVoice *voice,
                        uint32_t offset);

/**
 * Set voice end offset
 * \param offset new end offset
 */
void
AXSetVoiceEndOffset(AXVoice *voice,
                    uint32_t offset);

/**
 * Set voice sample data and end offset
 * \param offset new end offset
 * \param samples new samples
 */
void
AXSetVoiceEndOffsetEx(AXVoice *voice,
                      uint32_t offset,
                      const void *samples);

/**
 * Set the loop offset
 * \param offset new loop offset
 */
void
AXSetVoiceLoopOffset(AXVoice *voice,
                     uint32_t offset);

/**
 * Set the sample data and loop offset
 * \param offset new loop offset
 * \param samples new sample data
 */
void
AXSetVoiceLoopOffsetEx(AXVoice *voice,
                       uint32_t offset,
                       const void *samples);

/**
 * Enable or disable looping
 */
void
AXSetVoiceLoop(AXVoice *voice,
               AXVoiceLoop loop);

/**
 * Get number of times voice playback has looped automatically
 */
uint32_t
AXGetVoiceLoopCount(AXVoice *voice);

/**
 * Set the state of a voice (playing or stopped)
 * \see AXIsVoiceRunning
 */
void
AXSetVoiceState(AXVoice *voice,
                AXVoiceState state);

/**
 * Get whether a voice is playing
 * \see AXSetVoiceState
 */
BOOL
AXIsVoiceRunning(const AXVoice *voice);

void
AXSetVoiceAdpcm(AXVoice *voice,
                const AXVoiceAdpcm *adpcm);

void
AXSetVoiceAdpcmLoop(AXVoice *voice,
                    const AXVoiceAdpcmLoopData *loopData);

/**
 * Set voice volume and volume delta
 * \param voice
 * \param veData new volume and volume delta
 */
void
AXSetVoiceVe(AXVoice *voice,
             const AXVoiceVeData *veData);

/**
 * Set voice volume delta
 * \param voice
 * \param delta change in volume between samples
 */
void
AXSetVoiceVeDelta(AXVoice *voice,
                  int16_t delta);

/**
 * Set initial time delay before playing
 * \param voice
 * \param delay amount of time delay in terms of samples
 * \return -18 - voice is playing
 * \return -19 - delay is more than AXGetInputSamplesPerFrame
 */
AXResult
AXSetVoiceInitialTimeDelay(AXVoice *voice,
                           uint16_t delay);

void
AXSetVoicePriority(AXVoice *voice,
                   uint32_t priority);

void
AXSetVoiceRmtIIRCoefs(AXVoice *voice,
                      uint16_t filter,
                      ...);

void
AXSetVoiceSrc(AXVoice *voice,
              AXVoiceSrc *src);

/**
 * Set the sample rate conversion ratio
 * \param voice
 * \param ratio if linear, this is (source audio sample rate) / (renderer sample rate)
 */
AXVoiceSrcRatioResult
AXSetVoiceSrcRatio(AXVoice *voice,
                   float ratio);

void
AXSetVoiceSrcType(AXVoice *voice,
                  AXVoiceSrcType type);


void
AXSetVoiceType(AXVoice *voice,
               AXVoiceType type);


/**
 * Enable generating samples for Wiimotes
 * \param voice voice to generate samples from
 * \param on set TRUE to generate samples for Wiimotes
 * \see AXRmtGetSamples
 */
void
AXSetVoiceRmtOn(AXVoice *voice,
                uint16_t on);

/**
 * Set volume mix for GamePad 0
 * \param voice target voice
 * \param mix volume mix
 * \see AXSetVoiceDeviceMix
 */
void
AXSetVoiceDRCMix(AXVoice *voice,
                 const AXVoiceDRCMixData *mix);

/**
 * Set volume mix for Wii Remotes 0-3
 * \param voice target voice
 * \param mix volume mix for all remotes
 * \see AXSetVoiceDeviceMix
 */
void
AXSetVoiceRmtMix(AXVoice *voice,
                 const AXVoiceRmtMixData *mix);

/**
 * Set volume mix for TV
 * \param voice target voice
 * \param mix volume mix for TV
 * \see AXSetVoiceDeviceMix
 */
void
AXSetVoiceMix(AXVoice *voice,
              const AXVoiceTVMixData *mix);

/**
 * Set device volume mix for a voice
 * \param voice target voice
 * \param type device type
 * \param id device index
 * \param mixData volume mix data
 * \return 0 - success
 * \return -1 - device type is invalid
 * \return -2 - device id is invalid
 * \return -4 - voice is NULL
 * \return -5 - mixData is NULL
 * \see AXSetVoiceMix
 * \see AXSetVoiceRmtMix
 * \see AXSetVoiceDRCMix
 * \see AXSetMultiVoiceDeviceMix
 */
AXResult
AXSetVoiceDeviceMix(AXVoice *voice,
                    AXDeviceType type,
                    uint32_t id,
                    const AXVoiceDeviceMixData *mixData);

#ifdef __cplusplus
}
#endif

/** @} */
