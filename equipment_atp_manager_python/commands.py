"""Command pairs from mng_TestProc.c and the NIU workbench sample format."""

class Unavailable(OSError):
    """A command cannot run because its interface is unavailable."""


LEGACY = {
    "EXCALIBUR": """
        POWER_OFF
        POWER_ON
    """.split(),
    "SHMEM": """
        SET
        ASK_C
        GET
        CHECK
        ASK_R
        SET_ALL_DIO
    """.split(),
    "PSU": """
        PRIMARY_OUTPUT
        PRIMARY_VOLTAGE
        SECONDARY_OUTPUT
        SECONDARY_VOLTAGE
        GET_PRIMARY_CURRENT
        CHECK_PRIMARY_CURRENT
        GET_SECONDARY_CURRENT
        CHECK_SECONDARY_CURRENT
    """.split(),
    "OSC": """
        CONFIG_TIMEBASE
        CONFIG_CH
        CONFIG_TRIGGER
        INIT_ACQUISITION
        STOP_ACQUISITION
        READ_ACQUISITION
        GET_AMPLITUDE_V
        GET_FREQ_HZ
        GET_RISE_TIME_S
        GET_FALL_TIME_S
        GET_VOLTAGE_MAX_V
        GET_VOLTAGE_MIN_V
        GET_VOLTAGE_AVG_V
        GET_VOLTAGE_RMS_V
        GET_VOLTAGE_VPP_V
        GET_POS_OVERSHOOT_PC
        GET_NEG_OVERSHOOT_PC
        CHECK_AMPLITUDE_V
        CHECK_FREQ_HZ
        CHECK_RISE_TIME_S
        CHECK_FALL_TIME_S
        CHECK_VOLTAGE_MAX_V
        CHECK_VOLTAGE_MIN_V
        CHECK_VOLTAGE_AVG_V
        CHECK_VOLTAGE_RMS_V
        CHECK_VOLTAGE_VPP_V
        CHECK_POS_OVERSHOOT_PC
        CHECK_NEG_OVERSHOOT_PC
    """.split(),
    "GUI": """
        POPUP_ACTION
        POPUP_MEASURE
        WAIT_MSEC
    """.split(),
    "SWI": """
        CONNECT
        DISCONNECT
    """.split(),
    "DMM": """
        CONFIG_AC_CURR
        CONFIG_AC_VOLT
        CONFIG_DC_CURR
        CONFIG_DC_VOLT
        CONFIG_OHM
        GET_MEASUREMENT
        CHECK_MEASUREMENT
    """.split(),
    "SIG": """
        RESET
        CONFIG_GENERATOR
        GENERATOR_START
        GENERATOR_STOP
        CONFIG_ANALYZER
        CONFIG_MEASUREMENT_FREQ
        CONFIG_MEASUREMENT_ACVOLT
        CONFIG_MEASUREMENT_THDN_RATIO
        CONFIG_MEASUREMENT_SNR
        CONFIG_FILTER
        GET_MEASUREMENT_FREQ
        GET_MEASUREMENT_ACVOLT
        GET_MEASUREMENT_THDN_RATIO
        GET_MEASUREMENT_SNR
        CHECK_MEASUREMENT_FREQ
        CHECK_MEASUREMENT_ACVOLT
        CHECK_MEASUREMENT_THDN_RATIO
        CHECK_MEASUREMENT_SNR
        CHECK_RIPPLE
        CHECK_OUT_OF_BAND
        RECORD_MEASUREMENT_AS_REF
        CHECK_ATTENUATION
        CHECK_RIPPLE_COMPRES
    """.split(),
    "REP": """
        NOTE
    """.split(),
    "MATRIX": """
        SWITCH_ON
        SWITCH_OFF
    """.split(),
    "RELAY": """
        SWITCH_ON
        SWITCH_OFF
    """.split(),
    "SERIAL_TO_SPI": """
        SET_GPIO
    """.split(),
}

WORKBENCH = {"FT2232": ("SET", "CHECK"), "GPIO_EXPANDER": ("SET_GPIO",)}
