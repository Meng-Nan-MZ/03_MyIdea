#include "attitude_mode.h"

#include <assert.h>
#include <math.h>
#include <stdio.h>

static void test_enter_pitch_search_from_pasm(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;

    Attitude_HandleMode(&ctx);

    assert(ctx.bSubMode == SAT_MODE_PASM);
    assert(ctx.dwModeTime == 1U);
}

static void test_pitch_search_sets_y_axis_rate(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.controlTarget.bodyRateCmdDegPerSec[AXIS_Y] ==
           PITCH_SEARCH_RATE_Y_DEG_PER_SEC);
    assert(ctx.controlTarget.bodyRateCmdDegPerSec[AXIS_X] == 0.0);
    assert(ctx.controlTarget.bodyRateCmdDegPerSec[AXIS_Z] == 0.0);
}

static void test_mode_time_increments_each_call(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.dwModeTime = 41U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwModeTime == 42U);
}

static void test_non_pasm_is_not_processed(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_CSM;

    Attitude_HandleMode(&ctx);

    assert(ctx.bSubMode == SAT_MODE_CSM);
    assert(ctx.dwModeTime == 0U);
}

static void test_visible_sun_increments_counter(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 1U;
    ctx.sunSensorRollAngleDeg = 1.1;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwCounter == 1U);
}

static void test_negative_roll_angle_uses_absolute_value(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 1U;
    ctx.sunSensorRollAngleDeg = -1.1;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwCounter == 1U);
}

static void test_counter_resets_when_sp_is_zero(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 0U;
    ctx.sunSensorRollAngleDeg = 2.0;
    ctx.dwCounter = 9U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwCounter == 0U);
}

static void test_counter_resets_when_angle_not_greater_than_one_degree(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 1U;
    ctx.sunSensorRollAngleDeg = 1.0;
    ctx.dwCounter = 9U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwCounter == 0U);
}

static void test_counter_over_16_switches_to_csm(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 1U;
    ctx.sunSensorRollAngleDeg = 2.0;
    ctx.dwCounter = 16U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwCounter == 17U);
    assert(ctx.bSubMode == SAT_MODE_CSM);
}

static void test_timeout_over_5625_switches_to_rasm(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 0U;
    ctx.dwModeTime = 5625U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwModeTime == 5626U);
    assert(ctx.bSubMode == SAT_MODE_RASM);
}

static void test_timeout_equal_5625_does_not_switch_before_increment(void)
{
    AttitudeContext ctx;
    Attitude_InitContext(&ctx);

    ctx.bSubMode = SAT_MODE_PASM;
    ctx.SP = 0U;
    ctx.dwModeTime = 5624U;

    Attitude_HandlePitchSearchMode(&ctx);

    assert(ctx.dwModeTime == 5625U);
    assert(ctx.bSubMode == SAT_MODE_PASM);
}

int main(void)
{
    test_enter_pitch_search_from_pasm();
    test_pitch_search_sets_y_axis_rate();
    test_mode_time_increments_each_call();
    test_non_pasm_is_not_processed();
    test_visible_sun_increments_counter();
    test_negative_roll_angle_uses_absolute_value();
    test_counter_resets_when_sp_is_zero();
    test_counter_resets_when_angle_not_greater_than_one_degree();
    test_counter_over_16_switches_to_csm();
    test_timeout_over_5625_switches_to_rasm();
    test_timeout_equal_5625_does_not_switch_before_increment();

    printf("All pitch search mode tests passed.\n");
    return 0;
}
