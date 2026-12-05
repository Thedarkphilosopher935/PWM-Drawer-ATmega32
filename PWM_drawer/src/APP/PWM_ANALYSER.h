#ifndef PWM_ANALYSER_H_
#define PWM_ANALYSER_H_

void APP_init(void);      /* drivers, ISRs, static screen; enables interrupts */
void APP_process(void);   /* call forever from main(): never blocks long      */

#endif
