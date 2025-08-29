#include "ad5940_clk.h"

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
)
{
    pClkCfg->ADCClkDiv = ADCCLKDIV_1;

    pClkCfg->ADCCLkSrc = ADCCLKSRC_HFOSC;
    pClkCfg->SysClkSrc = SYSCLKSRC_HFOSC;

    pClkCfg->HFXTALEn = HFXTALEn;
    pClkCfg->HFOSCEn = bTRUE;
    pClkCfg->LFOSCEn = bFALSE;
    
    *HanWinEn = bTRUE;

    *SysClkFreq = 1.6E7;

    /* Step 1: Check Frequency */
    *freq_params = AD5940_GetFreqParameters(freq);

    // AVOIDING INCOHERENCY ERRORS BETWEEN EXCITATION AND MEASUREMENT FREQUENCIES DURING IMPEDANCE MEASUREMENTS
    if(freq<80000)
    {
        /* Update HSDAC update rate */
        *HsDacUpdateRate = 0x1B;
        /*Update ADC rate */
        *ADCRate = ADCRATE_800KHZ;
        *AdcClkFreq = 1.6E7;
        /* Change clock to 16MHz oscillator */
        freq_params->HighPwrMode = bFALSE;
        pClkCfg->HfOSC32MHzMode = bFALSE;
        pClkCfg->SysClkDiv = SYSCLKDIV_1;
        *AfePwr = AFEPWR_LP;
        *AfeBw = AFEBW_100KHZ;
    }
    /* High power mode */
    if(freq >= 80000)
    {
        /* Update HSDAC update rate */
        *HsDacUpdateRate = 0x07;
        /*Update ADC rate */
        *ADCRate = ADCRATE_1P6MHZ;
        *AdcClkFreq = 3.2E7;
        /* Change clock to 32MHz oscillator */
        freq_params->HighPwrMode = bTRUE;
        pClkCfg->HfOSC32MHzMode = bTRUE;
        pClkCfg->SysClkDiv = SYSCLKDIV_2;
        *AfePwr = AFEPWR_HP;
        *AfeBw = AFEBW_250KHZ;
    }

    *RatioSys2AdcClk = *SysClkFreq / *AdcClkFreq;

    return AD5940ERR_OK;
}
