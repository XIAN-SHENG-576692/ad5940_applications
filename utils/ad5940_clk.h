#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#include "ad5940.h"

/**
 * Refer to https://github.com/analogdevicesinc/ad5940-examples/blob/master/examples/AD5940_Impedance_Adjustable_with_frequency/Impedance.c, access date: 2025-08-11 11:07
 * 
 * Refer to HIGH SPEED DAC CIRCUITS, p. 43 of the datasheet.
 * 
 * Refer to AVOIDING INCOHERENCY ERRORS BETWEEN EXCITATION AND MEASUREMENT FREQUENCIES DURING IMPEDANCE MEASUREMENTS, p. 45 of the datasheet.
 * 
 * Refer to HIGH PERFORMANCE ADC CIRCUIT, p. 54 of the datasheet.
 * 
 * Refer to Table 41. Digital Filter Settings to Support Simultaneous 50 Hz/60 Hz Mains Rejection, p. 57 of the datasheet.
 * 
 * Refer to POWER MODES, p. 129 of the datasheet.
 * 
 * Refer to CLOCKING ARCHITECTURE, p. 132 of the datasheet.
 * 
 * Parameters:
 * @param HFXTALEn          @see CLKCfg_Type.
 * @param LFOSCEn           @see CLKCfg_Type.
 * @param freq_params       @see FreqParams_Type.
 * @param pClkCfg           @see CLKCfg_Type.
 * @param AfePwr            @see AD5940_AFEPwrBW.
 * @param AfeBw             @see AD5940_AFEPwrBW.
 * @param HsDacUpdateRate   @see HSDACCfg_Type.
 * 
 * @param ADCRate           @see ADCRATE_Const.
 * @param AdcClkFreq        @see ADC clock frequency value (in Hz). This term is referenced throughout the datasheet.
 * @param SysClkFreq        @see system clock frequency value (in Hz). This term is referenced throughout the datasheet.
 * @param RatioSys2AdcClk   @see SysClkFreq / AdcClkFreq.
 * 
 * @return AD5940Err    Error code indicating the success or failure of the operation.
 */
AD5940Err AD5940_ADCIMPCheckFreq(
    float freq,
    BoolFlag HFXTALEn,
    BoolFlag LFOSCEn,
    FreqParams_Type *const freq_params,
    CLKCfg_Type *const pClkCfg,
    BoolFlag *const HanWinEn,
    uint32_t *const AfePwr,
    uint32_t *const AfeBw,
    uint32_t *const HsDacUpdateRate,
    uint32_t *const ADCRate,
    float *const AdcClkFreq,
    float *const SysClkFreq,
    float *const RatioSys2AdcClk
);

#ifdef __cplusplus
}
#endif
