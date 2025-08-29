#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#include "ad5940.h"

#define AD5940_DATAFIFOTHRESH_UNCHANGE 0x00010000

/**
* @brief Generate ADC control sequence and write the commands to SRAM.
* @return return error code.
*/
static AD5940Err AD5940_ADCSEQCmdWrite(
	uint32_t SeqRamAddr,
    uint32_t SeqId,
    ClksCalInfo_Type clks_cal,
    BoolFlag EnterSleepEn,
    uint32_t *const SeqLen
);

#ifdef __cplusplus
}
#endif
