#pragma once
#include <sndcore2/voice.h>

/**
 * \defgroup sndcore2_multivoice Multi Voice
 * \ingroup sndcore2
 * Multichannel Audio Playback
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

typedef struct AXMultiVoice AXMultiVoice;
typedef struct AXMultiVoiceAcquireInfo AXMultiVoiceAcquireInfo;

struct AXMultiVoiceAcquireInfo
{
   WUT_PADDING_BYTES(0x4a);
   //! Number of audio channels
   uint16_t channelCount;
};
WUT_CHECK_OFFSET(AXMultiVoiceAcquireInfo, 0x4a, channelCount);
WUT_CHECK_SIZE(AXMultiVoiceAcquireInfo, 0x4c);

struct AXMultiVoice
{
   BOOL inUse;
   uint32_t channelCount;
   AXVoice *voices[6];
};
WUT_CHECK_OFFSET(AXMultiVoice, 0x0, inUse);
WUT_CHECK_OFFSET(AXMultiVoice, 0x4, channelCount);
WUT_CHECK_OFFSET(AXMultiVoice, 0x8, voices);
WUT_CHECK_SIZE(AXMultiVoice, 0x20);

/**
 * Acquire a group of voices for playing multichannel audio
 * \param voicePriority priority of sub-voices
 * \param callback function to call when voices are dropped
 * \param userData data to be passed to the callback
 * \param acquireInfo struct containing channel count
 * \param [out] outMultiVoice returned multi-voice
 * \return 0 - success
 * \return -20 - too many multi-voices acquired (max 96)
 * \return -21 - channel count > 6
 * \return -22 - failed to acquire all sub-voices
 * \see AXAcquireVoice
 * \see AXFreeMultiVoice
 */
int32_t
AXAcquireMultiVoice(int32_t voicePriority,
                    AXVoiceCallbackExFn *callback,
                    void *userData,
                    const AXMultiVoiceAcquireInfo *acquireInfo,
                    AXMultiVoice **outMultiVoice);

/**
 * Release a multi-voice
 * \param multiVoice target multi-voice
 * \note freeing a voice allows it to be reused in a later acquire
 * \see AXFreeVoice
 * \see AXFreeMultiVoice
 */
void
AXFreeMultiVoice(AXMultiVoice *multiVoice);

/**
 * Set data and sample offsets for the sub-voices
 * \param multiVoice target multi-voice
 * \param offsets array of voice offsets, of count equal to channel count
 * \note Ensure the offsets are set so that all sub-voices play for the same length of time
 */
void
AXSetMultiVoiceOffsets(AXMultiVoice *multiVoice,
                       const AXVoiceOffsets *offsets);

/**
 * Set current sample offset for all sub-voices
 * \param multiVoice target multi-voice
 * \param currentOffset offset to next sample to play
 */
void
AXSetMultiVoiceCurrentOffset(AXMultiVoice *multiVoice,
                             uint32_t currentOffset);

/**
 * Set end sample offset for all sub-voices
 * \param multiVoice target multi-voice
 * \param endOffset offset of last sample to play
 */
void
AXSetMultiVoiceEndOffset(AXMultiVoice *multiVoice,
                         uint32_t endOffset);

/**
 * Set loop sample offset for all sub-voices
 * \param multiVoice target multi-voice
 * \param loopOffset offset to start from when voices loop
 */
void
AXSetMultiVoiceLoopOffset(AXMultiVoice *multiVoice,
                          uint32_t loopOffset);

/**
 * Set the loop state for all sub-voices
 * \param multiVoice target multi-voice
 * \param loop loop state
 */
void
AXSetMultiVoiceLoop(AXMultiVoice *multiVoice,
                    enum AX_VOICE_LOOP loop);

/**
 * Set state for all sub-voices
 * \param multiVoice target multi-voice
 * \param state play state
 * \see AXSetVoiceState
 * \see AXIsMultiVoiceRunning
 */
void
AXSetMultiVoiceState(AXMultiVoice *multiVoice,
                     enum AX_VOICE_STATE state);

/**
 * Returns whether the multi-voice is playing
 * \note Only checks whether the first sub-voice is playing
 * \see AXIsVoiceRunning
 */
BOOL
AXIsMultiVoiceRunning(AXMultiVoice *multiVoice);

/**
 * Set volume for all sub-voices
 * \param multiVoice target multi-voice
 * \param ve volume data
 * \see AXSetVoiceVe
 */
void
AXSetMultiVoiceVe(AXMultiVoice *multiVoice,
                  const AXVoiceVeData *ve);

/**
 * Set multi-voice volume mix
 * \param multiVoice target multi-voice
 * \param deviceType type of target device
 * \param deviceIndex the index of the target device
 * \param busIndex the audio bus to play to
 * \param vol volume of the voice on device
 * \param delta change in volume per sample on the device
 * \see AXSetVoiceDeviceMix
 */
void
AXSetMultiVoiceDeviceMix(AXMultiVoice *multiVoice,
                         AXDeviceType deviceType,
                         uint32_t deviceIndex,
                         uint32_t busIndex,
                         uint16_t vol,
                         int16_t delta);

/**
 * Set the sample rate conversion type for all sub-voices
 * \param multiVoice target multi-voice
 * \param srcType sample rate conversion type
 * \see AXSetVoiceSrcRatio
 * \see AXSetMultiVoiceSrcType
 */
void
AXSetMultiVoiceSrcType(AXMultiVoice *multiVoice,
                       enum AX_VOICE_SRC_TYPE srcType);

/**
 * Set the sample rate conversion ratio for all sub-voices, interpreted according to the sample ratio conversion type
 * \param multiVoice voice group to modify
 * \param ratio conversion ratio
 * \returns 0
 * \see AXSetMultiVoiceSrcType
 * \see AXSetVoiceSrcRatio
 */
int32_t
AXSetMultiVoiceSrcRatio(AXMultiVoice *multiVoice,
                        float ratio);

#ifdef __cplusplus
}
#endif

/** @} */
