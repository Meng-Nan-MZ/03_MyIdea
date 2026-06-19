#include "attitude_mode.h"

#include <math.h>
#include <stddef.h>

static void SetPitchSearchControlTarget(AttitudeContext *ctx)
{
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_X] = 0.0;
    // TRACE: XX-FREQ5-2.3
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_Y] =
        PITCH_SEARCH_RATE_Y_DEG_PER_SEC;
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_Z] = 0.0;
}

void Attitude_InitContext(AttitudeContext *ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    ctx->bSubMode = SAT_MODE_UNKNOWN;
    ctx->dwModeTime = 0U;
    ctx->dwCounter = 0U;
    ctx->SP = 0U;
    ctx->sunSensorRollAngleDeg = 0.0;
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_X] = 0.0;
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_Y] = 0.0;
    ctx->controlTarget.bodyRateCmdDegPerSec[AXIS_Z] = 0.0;
}

void Attitude_HandleMode(AttitudeContext *ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    // TRACE: XX-FREQ5-2.1
    if (ctx->bSubMode == SAT_MODE_PASM)
    {
        Attitude_HandlePitchSearchMode(ctx);
    }
}

void Attitude_HandlePitchSearchMode(AttitudeContext *ctx)
{
    if (ctx == NULL)
    {
        return;
    }

    // TRACE: XX-FREQ5-2.2
    // This function is designed to be called by the scheduler every
    // PITCH_SEARCH_PERIOD_MS milliseconds.

    SetPitchSearchControlTarget(ctx);

    // TRACE: XX-FREQ5-2.4
    ctx->dwModeTime++;

    // TRACE: XX-FREQ5-2.5
    if ((ctx->SP == 1U) &&
        (fabs(ctx->sunSensorRollAngleDeg) >
         PITCH_SEARCH_SUN_ROLL_THRESHOLD_DEG))
    {
        ctx->dwCounter++;
    }
    else
    {
        // TRACE: XX-FREQ5-2.6
        ctx->dwCounter = 0U;
    }

    // TRACE: XX-FREQ5-2.7
    if (ctx->dwCounter > PITCH_SEARCH_VISIBLE_COUNTER_LIMIT)
    {
        ctx->bSubMode = SAT_MODE_CSM;
        return;
    }

    // TRACE: XX-FREQ5-2.8
    if (ctx->dwModeTime > PITCH_SEARCH_TIMEOUT_TICKS)
    {
        ctx->bSubMode = SAT_MODE_RASM;
    }
}
