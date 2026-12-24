#pragma once
#include "wut.h"

/**
 * \defgroup mic Microphone
 * \ingroup mic
 * GamePad microphone capture
 *
 * The MIC library uses a ring buffer to store samples captured from the microphone.
 * The buffer must be passed to \link MICInit \endlink via \link MICWorkMemory \endlink.
 * Samples are captured after a successful call to \link MICOpen \endlink, and are stored to the ring buffer.
 *
 * The sample cursor and number of available samples are queried via \link MICGetStatus \endlink,
 * and are updated via \link MICSetDataConsumed \endlink.
 *
 * @{
 */

#ifdef __cplusplus
extern "C" {
#endif

#define MIC_SAMPLE_RATE    320000
#define MIC_HANDLE_INVALID (-1)

typedef int32_t MICHandle;

typedef struct MICWorkMemory MICWorkMemory;
typedef struct MICStatus MICStatus;

typedef enum MICError
{
   //! Success
   MIC_ERROR_OK              = 0,
   //! State is invalid
   MIC_ERROR_INVALID_STATE   = -1,
   //! A parameter is invalid
   MIC_ERROR_INVALID_PARAM   = -2,
   //! Error occurred during a UAC or AVM call
   MIC_ERROR_AVM_UAC         = -3,
   //! IPC buffer creation failed
   MIC_ERROR_IPC_BUF_CREATE  = -4,
   //! Mic is already open
   MIC_ERROR_ALREADY_OPEN    = -5,
   //! Mic is not open
   MIC_ERROR_NOT_OPEN        = -6,
   //! Mic library not initialized
   MIC_ERROR_NOT_INITIALIZED = -7,
   //! GamePad not connected
   MIC_ERROR_NOT_ATTACHED    = -8,

} MICError;

typedef enum MICInstance
{
   //! GamePad 0
   MIC_INSTANCE_0 = 0,
   //! Gamepad 1
   MIC_INSTANCE_1 = 1
} MICInstance;

typedef enum MICProperty
{
   //! Sample rate
   MIC_PROPERTY_SAMPLE_RATE        = 0,
   MIC_PROPERTY_GAIN               = 1,
   //! Minimum gain value
   MIC_PROPERTY_GAIN_MIN           = 2,
   //! Maximum gain value
   MIC_PROPERTY_GAIN_MAX           = 3,
   //! Echo cancellation
   MIC_PROPERTY_ECHO_CANCELLATION  = 7,
   MIC_PROPERTY_AUTO_MIC_SELECTION = 8,
   MIC_PROPERTY_UNK_9              = 9
} MICProperty;

typedef enum MICStatusFlags
{
   MIC_FLAG_INITIALIZED       = 0x1,
   MIC_FLAG_OPEN              = 0x2,
   MIC_FLAG_OPEN_ALT          = 0x4,
   MIC_FLAG_WORKER_STOPPED    = 0x8,
   MIC_FLAG_UAC_OPEN          = 0x10,
   MIC_FLAG_WORKER_STOPPING   = 0x20,
   MIC_FLAG_AUTO_SELECTION    = 0x40,
   MIC_FLAG_ECHO_CANCELLATION = 0x80,
   MIC_FLAG_ATTACHED          = 0x100,
   MIC_FLAG_INITIALIZING      = 0x1000,
   MIC_FLAG_UNINITIALIZING    = 0x2000,
   MIC_FLAG_OPENING           = 0x4000,
   MIC_FLAG_CLOSING           = 0x8000,
   MIC_FLAG_GETTING_STATE     = 0x10000,
   MIC_FLAG_SETTING_STATE     = 0x20000,
   MIC_FLAG_STARTING_DRIVER   = 0x40000,
   MIC_FLAG_STOPPING_DRIVER   = 0x80000,
} MICStatusFlags;
WUT_CHECK_SIZE(MICStatusFlags, 0x4);

struct MICWorkMemory
{
   //! Maximum amount of samples at a time, must be at least 0x2800.
   uint32_t sampleMaxCount;
   //! A 0x40 aligned buffer of size sampleMaxCount * 2. Samples produced are 16-bit signed big-endian LPCM.
   void *sampleBuffer;
};
WUT_CHECK_OFFSET(MICWorkMemory, 0x00, sampleMaxCount);
WUT_CHECK_OFFSET(MICWorkMemory, 0x04, sampleBuffer);
WUT_CHECK_SIZE(MICWorkMemory, 0x08);

struct MICStatus
{
   MICStatusFlags flags;
   //! Number of available samples
   uint32_t availableSamples;
   //! Current position within sample buffer
   uint32_t bufferSamplePos;
};
WUT_CHECK_OFFSET(MICStatus, 0x00, flags);
WUT_CHECK_OFFSET(MICStatus, 0x04, availableSamples);
WUT_CHECK_OFFSET(MICStatus, 0x08, bufferSamplePos);
WUT_CHECK_SIZE(MICStatus, 0x0C);

/**
 * Initialize the microphone library.
 * The second parameter to MICInit is unused, any value is valid.
 */
MICHandle
MICInit(MICInstance instance,
        int unused,
        MICWorkMemory *workMemory,
        MICError *outError);

/**
 * Open microphone for audio capture and start recording samples.
 */
MICError
MICOpen(MICHandle handle);

/**
 * Query a microphone property
 */
MICError
MICGetState(MICHandle handle,
            MICProperty property,
            uint32_t *outStateVal);
/**
 * Set a microphone property
 */
MICError
MICSetState(MICHandle handle,
            MICProperty property,
            uint32_t stateVal);

/**
 * Get microphone status
 */
MICError
MICGetStatus(MICHandle handle,
             MICStatus *outStatus);

/**
 * Mark samples as consumed from buffer
 */
MICError
MICSetDataConsumed(MICHandle handle,
                   uint32_t numSamplesConsumed);

/**
 * Close microphone for audio capture and stop recording samples
 */
MICError
MICClose(MICHandle handle);

/**
 * Deinitialize microphone library
 * \note Also closes the microphone
 */
MICError
MICUninit(MICHandle handle);

#ifdef __cplusplus
}
#endif

/** @} */
