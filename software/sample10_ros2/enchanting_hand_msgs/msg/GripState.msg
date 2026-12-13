# Grip controller of hand_firmware (HLS3606M servos).
std_msgs/Header header

uint8 IDLE=0
uint8 APPROACH=1
uint8 GRIP=2
uint8 RELEASE=3
uint8 state

uint8 ONE_FINGER=0      # the index on an object
uint8 PINCH=1           # the index and the thumb
uint8 mode

float32 target          # target grip force [N]
float32 force           # grip force [N]: pinch = mean |F| of both sensors, one finger = |F| of the index
float32 force_index     # |F| of the index sensor [N]
float32 force_thumb     # |F| of the thumb sensor [N]
float32 current         # PI output: index closing current [mA]
float32 kp              # [mA/N]
float32 ki              # [mA/N/s]
