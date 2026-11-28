# Data

SenseBox_False_Alarm_Test.csv: 3.2-hour clean-air stability log.

Columns: ms, temp_C, humidity, mq_raw, mq_delta, state
- ms: milliseconds since the board started
- mq_delta: MQ135 reading minus the clean-air baseline
- state: GOOD / WARNING / BAD AIR

2,774 samples, 0 false alarms, 0 resets.
The serial capture recorded about one line every 4 s (the sketch samples
every 2 s), so some lines were dropped by the capture.
