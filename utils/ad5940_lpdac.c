#include "ad5940_lpdac.h"

#include <stdlib.h>

/** 
 * Default LPDAC resolution(2.5V internal reference).
 * @see page 30 of the datasheet.
*/
#define DAC12BITVOLT_1LSB   (2.2 / 4095.0)              // V
#define DAC6BITVOLT_1LSB    (64.0 * DAC12BITVOLT_1LSB)  // V

void AD5940_DacDataBits2LPDACDAT(
    uint16_t DacData6Bit,
    uint16_t DacData12Bit,
    uint32_t *const LPDACDAT
)
{
    *LPDACDAT = (((uint32_t) (DacData6Bit)) << 12) | ((uint32_t) (DacData12Bit));
    return AD5940ERR_OK;
}

void AD5940_LPDACDAT2DacDataBits(
    uint32_t LPDACDAT,
    uint16_t *const DacData6Bit,
    uint16_t *const DacData12Bit
)
{
    *DacData6Bit = LPDACDAT >> 12;
    *DacData12Bit = LPDACDAT & 0xFFF;
    return AD5940ERR_OK;
}

AD5940Err AD5940_DacData6Bit2Volt(
    uint16_t DacData6Bit,
    LPDACPara_Type LPDACPara,
    float *const Volt
)
{
    if(DacData6Bit > 0x3F) return AD5940ERR_PARA;
    *Volt = (DacData6Bit * DAC6BITVOLT_1LSB) * LPDACPara.kC2V_DAC6B + LPDACPara.bC2V_DAC6B;
}

AD5940Err AD5940_DacData12Bit2Volt(
    uint16_t DacData12Bit,
    LPDACPara_Type LPDACPara,
    float *const Volt
)
{
    if(DacData12Bit > 0xFFF) return AD5940ERR_PARA;
    *Volt = (DacData12Bit * DAC6BITVOLT_1LSB) * LPDACPara.kC2V_DAC12B + LPDACPara.bC2V_DAC12B;
}

AD5940Err AD5940_LPDACDAT2Volt(
    uint32_t LPDACDAT,
    LPDACPara_Type LPDACPara,
    float *const Volt6Bit,
    float *const Volt12Bit
)
{
    AD5940Err err = AD5940ERR_OK;
    uint16_t DacData6Bit;
    uint16_t DacData12Bit;

    AD5940_LPDACDAT2DacDataBits(
        LPDACDAT,
        &DacData6Bit,
        &DacData12Bit
    );

    if(DacData6Bit > 0x3F) return AD5940ERR_PARA;
    if(DacData12Bit > 0xFFF) return AD5940ERR_PARA;

    *Volt6Bit = 0.2 + ((DacData6Bit * DAC6BITVOLT_1LSB) * LPDACPara.kC2V_DAC6B) + LPDACPara.bC2V_DAC6B;

    if(DacData12Bit > (DacData6Bit * 64)) DacData12Bit--;
    *Volt12Bit = 0.2 + ((DacData12Bit * DAC12BITVOLT_1LSB) * LPDACPara.kC2V_DAC12B) + LPDACPara.bC2V_DAC12B;

    return err;
}

AD5940Err AD5940_Volt2LPDACDAT(
    float Volt6Bit,
    float Volt12Bit,
    LPDACPara_Type LPDACPara,
    uint32_t *const LPDACDAT
)
{
    uint16_t DacData6Bit;
    uint16_t DacData12Bit;

    DacData6Bit = (Volt6Bit - LPDACPara.bC2V_DAC6B) / LPDACPara.kC2V_DAC6B / DAC6BITVOLT_1LSB;
    if(DacData6Bit > 0x3F) return AD5940ERR_PARA;

    DacData12Bit = (Volt12Bit - LPDACPara.bC2V_DAC12B) / LPDACPara.kC2V_DAC12B / DAC12BITVOLT_1LSB;
    if(DacData12Bit > 0xFFF) return AD5940ERR_PARA;

    if((DacData12Bit + 1) > (DacData6Bit * 64)) DacData12Bit++;
    return AD5940ERR_OK;
}
