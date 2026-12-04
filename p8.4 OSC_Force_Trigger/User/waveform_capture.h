/*
 * waveform_capture.h
 *
 *  Created on: Dec 3, 2026
 *      Author: 14170
 */

#ifndef WAVEFORM_CAPTURE_H_
#define WAVEFORM_CAPTURE_H_

void WaveformCapture_Init(void);
float *WaveformCapture_GetWaveform(void);
int WaveformCapture_GetWaveformLength(void);

#endif /* WAVEFORM_CAPTURE_H_ */
