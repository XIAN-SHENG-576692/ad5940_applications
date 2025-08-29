#pragma once

#ifdef __cplusplus
extern "C"
{
#endif

#include "ad5940.h"

/**
 * @brief Options for signal inversion in Differential Pulse Voltammetry (DPV) measurements.
 * 
 * This enumeration defines the possible inversion options that can be applied during DPV measurements.
 */
typedef enum {
    AD5940_DPV_INVERSION_NONE,      /**< No inversion is applied. */
    AD5940_DPV_INVERSION_BOTH,      /**< Invert both anodic and cathodic signals. */
    AD5940_DPV_INVERSION_CATHODIC,  /**< Invert only the cathodic signal. */
    AD5940_DPV_INVERSION_ANODIC,    /**< Invert only the anodic signal. */
} AD5940_DPV_INVERSION;

/**
 * @brief Macro to validate if a given inversion option is valid.
 * 
 * This macro checks if the provided option is one of the defined inversion options.
 * 
 * @param option The inversion option to validate.
 * 
 * @return Non-zero if the option is valid, zero otherwise.
 */
#define AD5940_DPV_is_inversion(option) (\
    (option == AD5940_DPV_INVERSION_NONE) || \
    (option == AD5940_DPV_INVERSION_BOTH) || \
    (option == AD5940_DPV_INVERSION_CATHODIC) || \
    (option == AD5940_DPV_INVERSION_ANODIC) \
)

/**
 * @brief Parameters for the AD5940 Electrochemical Differential Pulse Voltammetry (DPV) operation.
 */
typedef struct 
{
    float e_begin;    /**< Starting potential of the scan, in millivolts (mV). */
    float e_end;      /**< Ending potential of the scan, in millivolts (mV). */
    float e_step;    /**< Step potential between measurements, in millivolts (mV). */
    float e_pulse;   /**< Pulse amplitude, in millivolts (mV). */
    float t_pulse;   /**< Pulse duration, in milliseconds (ms). */
    float scan_rate; /**< Rate of potential change during the scan, in millivolts per second (mV/s). */
    AD5940_DPV_INVERSION inversion; /**< Option to invert the signal during measurement. */
}
AD5940_DPV_PARAM;

AD5940Err AD5940_DPV_PARAM_check(
    AD5940_DPV_PARAM param
);

AD5940Err AD5940_DPV_get_t_interval(
    AD5940_DPV_PARAM param,
    float *const t_interval
);

AD5940Err AD5940_DPV_writeSEQ(
    AD5940_DPV_PARAM param,
	uint32_t SeqRamAddr,
    uint32_t SeqIdStep,
    uint32_t SeqIdPulse,
    BoolFlag EnterSleepEn,
    uint32_t *const SeqLen
);

/**
 * @brief Calculates the number of remaining FIFO data points required to complete the 
 *        Differential Pulse Voltammetry (DPV) operation.
 * 
 * @param param         DPV parameter settings.
 * @param FIFOCnt       Pointer to a variable where the calculated remaining FIFO count 
 *                      will be stored.
 * 
 * @return AD5940Err                 Error code indicating success (0) or failure.
 */
AD5940Err AD5940_DPV_get_fifo_count(
    const AD5940_DPV_PARAM *param,
    uint16_t *const FIFOCnt
);

/**
 * @brief Converts ADC data to current values for Differential Pulse Voltammetry (DPV).
 * 
 * This function processes ADC data retrieved from the AD5940 and converts it to current 
 * values based on the provided calibration and configuration parameters. It is used in 
 * Differential Pulse Voltammetry (DPV) experiments.
 * 
 * @param ADCcodeStep           The ADC data retrieved from the FIFO.
 * @param ADCcodePulse          The ADC data retrieved from the FIFO.
 * @param RtiaCalValue          Pointer to the RTIA calibration value. This parameter is obtained from RTIA calibration functions 
 *                              like @ref AD5940_HSRtiaCal or @ref AD5940_LPRtiaCal.
 * @param ADCPga                ADC Programmable Gain Amplifier (PGA) gain value. Refer to @ref ADCPGA_Const.
 * @param VRef1p82              Reference voltage used for the ADC (in volts). Refer to the AD5940 datasheet for details.
 * @param current               Pointer to an array where the calculated current values (in microamperes) will be stored.
 *
 * @return AD5940Err            Returns an error code of type `AD5940Err`. A value of 0 indicates success, while other values 
 *                              indicate specific errors encountered during the conversion process.
 */
AD5940Err AD5940_DPV_convert_ADC_to_current(
    const uint32_t ADCcodeStep,
    const uint32_t ADCcodePulse,
    const fImpPol_Type *const RtiaCalValue,
    const uint32_t ADCPga,
    const float VRef1p82,
    float *const current
);

#ifdef __cplusplus
}
#endif
