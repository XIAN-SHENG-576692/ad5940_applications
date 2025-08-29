#include "ad5940_dpv.h"

#include "ad5940_utils.h"

AD5940Err AD5940_DPV_PARAM_check(
    AD5940_DPV_PARAM param
)
{
    AD5940Err err;
    float t_interval;
    if(param.e_step <= 0) return AD5940ERR_PARA;
    if(param.e_pulse <= 0) return AD5940ERR_PARA;
    if(param.t_pulse <= 0) return AD5940ERR_PARA;
    if(param.scan_rate <= 0) return AD5940ERR_PARA;
    err = AD5940_DPV_get_t_interval(
        param,
        &t_interval
    );
    if(err) return err;
    if(param.t_pulse >= t_interval) return AD5940ERR_PARA;
    if(!AD5940_DPV_is_inversion(param.inversion)) return AD5940ERR_PARA;
    return AD5940ERR_OK;
}

AD5940Err AD5940_DPV_get_t_interval(
    AD5940_DPV_PARAM param,
    float *const t_interval
)
{
    if(param.e_step <= 0) return AD5940ERR_PARA;
    if(param.scan_rate <= 0) return AD5940ERR_PARA;
    *t_interval = param.e_step / param.scan_rate;
    return AD5940ERR_OK;
}

#define _E_STEP_REAL(param) ((param.e_end > param.e_begin)\
        ? param.e_step\
        : -param.e_step)

static inline float _E_PULSE_REAL(
    AD5940_DPV_PARAM param
)
{
    switch (param.inversion)
    {
    case AD5940_DPV_INVERSION_NONE:
        return (param.e_end > param.e_begin) ? param.e_pulse : -(param.e_pulse);

    case AD5940_DPV_INVERSION_BOTH:
        return (param.e_end > param.e_begin) ? (-param.e_pulse) : param.e_pulse;
    
    case AD5940_DPV_INVERSION_CATHODIC:
        return param.e_pulse;
    
    case AD5940_DPV_INVERSION_ANODIC:
        return (-param.e_pulse);
    }
    return 0.0;
}

#define _T_INTERVAL(param) (param.e_step / param.scan_rate)
static inline uint16_t _STEP_NUMBER(
    AD5940_DPV_PARAM param
) {
    float total = fabsf((param.e_end - param.e_begin) / param.e_step);
    float intpart;
    modff(total, &intpart);
    return (uint16_t)(intpart + 1.0f) * 2;
}

static inline float _INDEX_TO_VOLT(
    AD5940_DPV_PARAM param,
    uint16_t index,
    float e_step_real,
    float e_pulse_real
)
{
    if(index % 2 == 0) return param.e_begin + (e_step_real * floor(((float) index) / 2.0));
    else return param.e_begin + e_pulse_real + (e_step_real * floor(((float) index) / 2.0));
}

AD5940Err AD5940_DPV_writeSEQ(
    const AD5940_DPV_PARAM param,
	const uint32_t SeqRamAddr,
    const uint32_t SeqIdStep,
    const uint32_t SeqIdPulse,
    const BoolFlag EnterSleepEn,
    uint32_t *const SeqLen
)
{
    AD5940Err error = AD5940ERR_OK;

    error = AD5940_DPV_PARAM_check(param);
    if(error != AD5940ERR_OK) return error;

    uint16_t step_number = _STEP_NUMBER(param);

	#define SEQLEN_ONESTEP (EnterSleepEn == bTRUE) ? 4L : 3L  /* How many sequence commands are needed to update LPDAC. */
	uint32_t SeqCmdBuff[SEQLEN_ONESTEP];

	uint32_t current_address = SeqRamAddr;

    uint32_t lpdac_dat_bit;
	BoolFlag now_is_step = bTRUE;

    float e_current;

    float e_step_real;
    float e_pulse_real;
    
    e_step_real = _E_STEP_REAL(
        param
    );

    e_pulse_real = _E_PULSE_REAL(
        param
    );

	for(size_t i=0; i<step_number; i++)
	{
        e_current = _INDEX_TO_VOLT(
            param,
            i,
            e_step_real,
            e_pulse_real
        );
        // error = AD5940_ELECTROCHEMICAL_calculate_lpdac_dat_bits_by_potential(
        //     e_current,
        //     potential_cal_factor,
        //     potential_cal_bias,
        //     &lpdac_dat_bit
        // );
        if(error != AD5940ERR_OK) return error;
		SeqCmdBuff[0] = SEQ_WR(REG_AFE_LPDACDAT0, lpdac_dat_bit);
		SeqCmdBuff[1] = SEQ_WAIT(10); /* !!!NOTE LPDAC need 10 clocks to update data. Before send AFE to sleep state, wait 10 extra clocks */
        // AD5940_get_change_sequence_info_command(
        //     (now_is_step) ? SeqIdPulse : SeqIdStep,
        //     (i == (step_number - 1)) ? SeqRamAddr : (current_address + SEQLEN_ONESTEP),
        //     SEQLEN_ONESTEP,
        //     SeqCmdBuff + 2
        // );
		AD5940_SEQCmdWrite(current_address, SeqCmdBuff, SEQLEN_ONESTEP);
        now_is_step = (now_is_step == bTRUE) ? bFALSE : bTRUE;
        current_address += SEQLEN_ONESTEP;
	}
    *SeqLen = current_address - SeqRamAddr;

    // AD5940_write_change_sequence_info_command(
    //     SeqIdStep,
    //     SeqRamAddr,
    //     SEQLEN_ONESTEP
    // );

    // AD5940_write_change_sequence_info_command(
    //     SeqIdPulse,
    //     SeqRamAddr + SEQLEN_ONESTEP,
    //     SEQLEN_ONESTEP
    // );

	return AD5940ERR_OK;
}
