#ifndef ATTITUDE_MODE_H
#define ATTITUDE_MODE_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum
{
    SAT_MODE_UNKNOWN = 0,
    SAT_MODE_PASM,
    SAT_MODE_CSM,
    SAT_MODE_RASM
} SatMode;

typedef struct
{
    double bodyRateCmdDegPerSec[3];
} ControlTarget;

typedef struct
{
    SatMode bSubMode;
    uint32_t dwModeTime;
    uint32_t dwCounter;
    uint8_t SP;
    double sunSensorRollAngleDeg;
    ControlTarget controlTarget;
} AttitudeContext;

enum
{
    AXIS_X = 0,
    AXIS_Y = 1,
    AXIS_Z = 2
};

#define PITCH_SEARCH_RATE_Y_DEG_PER_SEC (-0.5)
#define PITCH_SEARCH_PERIOD_MS (160U)
#define PITCH_SEARCH_SUN_ROLL_THRESHOLD_DEG (1.0)
#define PITCH_SEARCH_VISIBLE_COUNTER_LIMIT (16U)
#define PITCH_SEARCH_TIMEOUT_TICKS (5625U)

void Attitude_InitContext(AttitudeContext *ctx);
void Attitude_HandleMode(AttitudeContext *ctx);
void Attitude_HandlePitchSearchMode(AttitudeContext *ctx);

#ifdef __cplusplus
}
#endif

#endif
