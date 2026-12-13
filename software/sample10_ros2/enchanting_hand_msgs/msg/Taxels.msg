# Taxel array of one Paxini PX6AX fingertip sensor (raw values, in the sensor's taxel order).
# GEN4 DP-S2015-Elite: 85 taxels, GEN3: 52 (the length tells the generation). Fx, Fy: -128..127, Fz: 0..255 (raw, not calibrated to N).
std_msgs/Header header
int8[] fx
int8[] fy
uint8[] fz
