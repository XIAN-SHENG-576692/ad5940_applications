/**
 * @file ad5940_electrochemical_utility.h
 * @brief Provides common operations for AD5940 electrochemical applications.
 * 
 * This file includes utility functions and configurations related to AD5940's 
 * electrochemical operations. Key features include:
 * - Writing ADC sample sequence commands.
 * - Configuring SRAM to distribute sequence storage and FIFO management.
 * - Configuring ADC filter and DFT settings for electrochemical measurements.
 */

#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#include "ad5940.h"
#include "ad5940_utils.h"
#include "ad5940_electrochemical_utils.h"

#define ADC_SEQID SEQID_0
#define ADC_REG_WUPTMR_WUPL REG_WUPTMR_SEQ0WUPL
#define ADC_REG_WUPTMR_WUPH REG_WUPTMR_SEQ0WUPH

/**
 * @brief Writes the configuration commands for ADC sequence operations.
 * 
 * This function writes the necessary sequence commands to configure the ADC, 
 * DFT, and clock settings for electrochemical measurements. The configuration 
 * details are based on the provided parameters, and the sequence address is updated.
 * 
 * @param sequence_address          The address for writing the sequence.
 * @param FIFOSize                  Refer to the datasheet P.91 "Command Memory" and @ref FIFOCfg_Type
 * @param SeqMemSize                Refer to the datasheet P.91 "Command Memory" and @ref SEQCfg_Type
 * @param adc_filter                Pointer to the ADC filter configuration structure. 
 *                                  See `ADCFilterCfg_Type` for details.
 * @param dft                       Pointer to the DFT configuration structure. 
 *                                  See `DFTCfg_Type` for details.
 * @param clock_cfg                     Clock configuration. Obtainable via 
 *                                  @ref AD5940_set_active_power 
 *                                  in utility/ad5940_utility_power.h.
 * @param DataType                  The data type configuration for ADC outputs. 
 *                                  Refer to @ref DATATYPE_Const for options.
 * @param sequence_commands_length  Pointer to store the command length of the written sequence.
 * 
 * @return AD5940Err       Error code indicating success or failure of the operation:
 *                         - `AD5940Err_OK`: Operation was successful.
 *                         - Other values indicate specific errors.
 */
AD5940Err AD5940_ELECTROCHEMICAL_write_sequence_commands_config(
    const uint32_t sequence_address,
    const uint32_t FIFOSize,
    const uint32_t SeqMemSize,
    const AD5940_ClockConfig *const clock_cfg,
    const DFTCfg_Type *const dft,
    const uint32_t ADCAvgNum,
    const uint32_t ADCSinc2Osr,
    const uint32_t ADCSinc3Osr,
    const BoolFlag BpNotch,
    const uint32_t DataCount,
    const uint32_t DataType,
    uint32_t *const sequence_commands_length
);

#ifdef __cplusplus
}
#endif
