"""Verified PrivateNIU layout for source revision 3b3a4cc7f3d6798499d0ab6a99a8db966dd5b758.

Keep positional tables in C declaration order. Offsets are payload-relative.
"""
from dataclasses import dataclass


@dataclass(frozen=True)
class Field:
    group: str
    name: str
    offset: int
    kind: str
    bit: int | None = None
    msb: int | None = None
    unit: str = ""
    note: str = ""


ANALOG = (
    ("Compressor_Discharge_Pressure", 256, "psia", ""),
    ("Oil_Accumulator_Pressure", 128, "psia", ""),
    ("GB_Oil_Pressure", 256, "psia", ""),
    ("Pwr_Sect_Oil_Pressure", 128, "psia", ""),
    ("BPIS_FWD", 256, "psia", ""),
    ("BPIS_AFT", 256, "psia", ""),
    ("Propeller_One_Per_Rev_Bit_Signal", 4096, "", ""),
    ("WFE_Start_Bit_Signal", 4096, "", ""),
    ("WFE_Stop_Bit_Signal", 4096, "", ""),
    ("Spark_A_Bit_Signal", 4096, "", ""),
    ("Spark_B_Bit_Signal", 4096, "", ""),
    ("Oil_Cooler_Flap_Transmitter", 64, "", ""),
    ("PB_Vel", None, "", "No active scale in InputSignalConfig.c"),
    ("Brushblock_RMS_X", 256, "", ""),
    ("Brushblock_RMS_Y", 256, "", ""),
    ("Brushblock_RMS_Z", 256, "", ""),
    ("Compressor_Discharge_Temperature", 256, "°C", ""),
    ("Oil_Tank_Temperature", 256, "°C", ""),
    ("Oil_Cooler_Outlet_Temperature", 256, "°C", ""),
    ("Fuel_Tank_Temperature_Main", 128, "°C", ""),
    ("Brake_Temperature_Rear", 256, "°C", ""),
    ("Brake_Temperature_Front", 256, "°C", ""),
    ("Fuel_Tank_Temperature_Aux", 128, "°C", "StepExecutorManager also increments this raw field"),
    ("Prop_OnePerRev", 32, "Hz", ""),
    ("Spark_Rate_B", 8, "Hz", ""),
    ("Spark_Rate_A", 8, "Hz", ""),
    ("Fuel_Flow", 4096, "ticks", "Firmware publishes ECAP tick delta"),
    ("Oil_Tank_Level", None, "", "Firmware acquisition lacks installed-sensor calibration"),
)
VIBRATION = (
    ("Ampl_BB_500_2_3000Hz", 32, "", ""),
    ("Ampl_NG_Speed", 32, "", ""),
    ("Ampl_NP_Speed", 32, "", ""),
    ("Ampl_Prop_Speed", 32, "", ""),
    ("Ampl_BB_130_2_180Hz", 32, "", ""),
    ("phase_angle", 256, "", ""),
)
VELOCIMETER = (
    ("Ampl_Prop_Speed", 32, "", ""),
    ("phase_angle", 256, "", ""),
)
DISCRETE = (
    "Starter_Valve_Position_Pressure_Switch",
    "Nacelle_Preheat_Valve_Position_Switch",
    "Low_Fuel_Pressure_Switch",
    "Power_Section_Oil_Filter_Impending_Bypass_Switch",
    "Propeller_Ground_Beta_Enable",
    "Gearbox_Oil_Filter_Impending_Bypass_Switch",
    "Fuel_Filter_Impending_Bypass_Switch",
    "Scavenge_Oil_Filter_Impending_Bypass_Switch",
    "Low_Fuel_Temperature_Switch",
    "Oil_Cooling_Augmentation_Pressure_Switch",
    "Two_Pole_Chip_Detectors_Magnetic_Gearbox",
    "Two_Pole_Chip_Detectors_Magnetic_GMAD",
    "Two_Pole_Chip_Detectors_Magnetic_Power_Section",
    "Bit_OCA_1",
    "Bit_OCA_2",
    "Bit_ICE_1",
    "Bit_ICE_2",
    "Bit_NPH_1",
    "Bit_NPH_2",
    "BBW_FLAG",
    "BBW_N_FLAG",
    "BBW_P_FLAG",
)
INPUT_BIT = (
    "GPIO_Pbit",
    "SPI_Pbit",
    "ADC_Pbit",
    "Velocimeter_Pbit",
    "Temperature_1_Pbit",
    "Temperature_2_Pbit",
    "Temperature_3_Pbit",
    "Temperature_4_Pbit",
    "Starter_Valve_Position_Switch_Bit",
    "Nacelle_Preheat_Valve_Position_Switch_Bit",
    "Low_Fuel_Pressure_Switch_Bit",
    "Power_Section_Oil_Filter_Impending_Bypass_Switch_Bit",
    "Propeller_Ground_Beta_Enable_Bit",
    "Gearbox_Oil_Filter_Impending_Bypass_Switch_Bit",
    "Fuel_Filter_Impending_Bypass_Switch_Bit",
    "Scavenge_Oil_Filter_Impending_Bypass_Switch_Bit",
    "Low_Fuel_Temperature_Switch_Bit",
    "Oil_Cooling_Augmentation_Pressure_Switch_Bit",
    "Gearbox_Chips_Bit",
    "GMAD_Chips_Bit",
    "Power_Section_Chips_Bit",
    "Compressor_Discharge_Temperature_Bit",
    "Oil_Tank_Temperature_Bit",
    "Oil_Cooler_Outlet_Temperature_Bit",
    "Brake_Temperature_Front_Bit",
    "Brake_Temperature_Rear_Bit",
    "Fuel_Tank_Temperature_Main_Bit",
    "Fuel_Tank_Temperature_Aux_Bit",
    "Compressor_Discharge_Pressure_Bit",
    "Oil_Accumulator_Pressure_Bit",
    "Gearbox_Oil_Pressure_Bit",
    "Power_Section_Oil_Pressure_Bit",
    "BPIS_FWD_Bit",
    "BPIS_AFT_Bit",
    "OCA_1_Bit",
    "OCA_2_Bit",
    "ICE_1_Bit",
    "ICE_2_Bit",
    "NPH_1_Bit",
    "NPH_2_Bit",
    "OCFT_Bit",
    "Prop_Brush_Block_Worn_Bit",
    "Turbine_Accelerometer_Bit",
    "Compressor_Accelerometer_Bit",
    "Gearbox_Accelerometer_Bit",
    "Prop_OnePerRev_Ref_Bit",
    "WFE_Start_Bit",
    "WFE_Stop_Bit",
    "Spark_Rate_A_Bit",
    "Spark_Rate_B_Bit",
    "Temperature_1_Bit",
    "Temperature_2_Bit",
    "Temperature_3_Bit",
    "Temperature_4_Bit",
    "Supply_3V3_ADC_A_Bit",
    "Supply_3V3_ADC_B_Bit",
    "Supply_1V2_ADC_A_Bit",
    "Supply_1V2_ADC_B_Bit",
    "Supply_3V3_Current_Sense_Bit",
    "Supply_1V2_Current_Sense_Bit",
)
PERIPHERAL_FAULT = (
    "INPUT_PERIPHERAL_FAULT_STRAIN_GAGE",
    "INPUT_PERIPHERAL_FAULT_RTD",
    "INPUT_PERIPHERAL_FAULT_AD_VOLTAGE_REFERENCE",
    "INPUT_PERIPHERAL_FAULT_TEN_VOLT_EXCITATION",
    "INPUT_PERIPHERAL_FAULT_POWER_SUPPLY",
    "INPUT_PERIPHERAL_FAULT_OIL_LEVEL_EXCITATION_CONTROL",
    "INPUT_PERIPHERAL_FAULT_PROP_BRUSH_BLOCK_CIRCUIT",
    "INPUT_PERIPHERAL_FAULT_TURBINE_VIBRATION_PROCESSING",
    "INPUT_PERIPHERAL_FAULT_COMPRESSOR_VIBRATION_PROCESSING",
    "INPUT_PERIPHERAL_FAULT_GEARBOX_VIBRATION_PROCESSING",
)


def analog_fields(group, definitions, offset):
    return tuple(
        Field(group, name, offset + 2 * index, "i16", msb=msb, unit=unit, note=note)
        for index, (name, msb, unit, note) in enumerate(definitions)
    )


def arm_bit_fields(group, names, offset):
    return tuple(
        Field(group, name, offset + 4 * (index // 32), "u32", bit=31 - index % 32)
        for index, name in enumerate(names)
    )


FIELDS = (
    *analog_fields("inputAnalog", ANALOG, 0),
    *analog_fields("inputAnalog.Trbn_Vibr_Sensor", VIBRATION, 56),
    *analog_fields("inputAnalog.Compressor_Vibr_Sensor", VIBRATION, 68),
    *analog_fields("inputAnalog.GB_Vibr_Sensor", VIBRATION, 80),
    *analog_fields("inputAnalog.Velocimeter", VELOCIMETER, 92),
    *arm_bit_fields("inputDiscrete", DISCRETE, 96),
    Field("inputBit", "inputBit[0]", 100, "u32"),
    Field("inputBit", "inputBit[1]", 104, "u32"),
    *arm_bit_fields("inputBit", INPUT_BIT, 100),
    Field("inputPeripheralFault", "faultWord", 108, "u16", note="1 = fault"),
    *(
        Field("inputPeripheralFault", name, 108, "u16", bit=index, note="1 = fault")
        for index, name in enumerate(PERIPHERAL_FAULT, start=1)
    ),
)
