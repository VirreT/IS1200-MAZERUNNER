//---------------
//--- input.c ---
//---------------

#include "IO/input.h"

/* functions defined in switches.c for reading switches and the button */
int get_sw(void);
int get_btn(void);

/* static variable declarations */
static int stableSw;    //accepted switch state
static int candidateSw; //switch state being checked for stability
static int stableReads; //number of consecutive matched readings
static int previousButton; //button state from the previous state

void input_init(void)
{
    /* four pointers to the hardware timers registers */
    volatile unsigned int *timerStatus   = (volatile unsigned int *)0x04000020; //points to the timers status register (whether the interval has elapsed)
    volatile unsigned int *timerControl  = (volatile unsigned int *)0x04000024; //points to the control register used to start, stop and configure the timer
    volatile unsigned int *timer_periodl = (volatile unsigned int *)0x04000028; //points to the lower 16 bits of the timers period value
    volatile unsigned int *timer_periodh = (volatile unsigned int *)0x0400002C; //points to the upper 16 bits of the timers period value

    //stop the timer so we can configure its interval before restarting it
    *timerControl = 0x8; //stop the timer before configuring it (0x8 = 1000 in binary, setting the STOP bit, bit 3, to 1).
    
    //timer counts from 2 999 999 to 0, 3 million clock cycles
    //with a 30 MHz timer clock, this takes 0.1 seconds, allowing 10 switch checks per second.
    *timer_periodl = 0xC6BF; //set the lower 16 bits to the timer period
    *timer_periodh = 0x002D; //set the upper 16 bits to the timer period
    
    //0x6 = 0110, bit 0 = ITO (timer interrupts disabled), bit 1 = CONT (automatically start the timer after an intervall), bit 2 = START (start the timer) 
    *timerStatus = 0; //clear any previous timeout flag 
    *timerControl = 0x6; //start the timer in continous mode, with interrupts disabled (0x6=0110)

    stableSw = get_sw() & 0x3F; //read SW0-SW5 as the intitial accepted switch state
    candidateSw = stableSw; //use the same state as the intial candidate
    stableReads = 0; //reset the couter for matcing readings
    previousButton = get_btn(); //save the initial button state
}

void input_update(InputState *input) {
    volatile unsigned int *timerStatus = (volatile unsigned int *)0x04000020; // creates a pointer to the hardware timers status register on address 0x04000020

    if (*timerStatus & 0x1) { //If bit 0 is 1 the timer intervall has elapsed. Run the block
        *timerStatus = 0; // clear the timeout flag by resetting bit 0 to 0

        int rawSw = get_sw() & 0x3F; // read the current state of SW0-SW5, saved as a number in rasSw, 0x3F keeps the lowest 6 bits

        /* Reduce switch bounce by requiring two consecutive matching readings */
        if (rawSw != candidateSw) {
            candidateSw = rawSw;
            stableReads = 1;
        } else if (stableReads < 2) {
            stableReads++;
        }
        if (stableReads == 2) {
            stableSw = candidateSw;
        }
    }

    input->algorithm = stableSw & 0x3;          // SW0-SW1: algortihm
    input->sizeChoice = (stableSw >> 2) & 0x3;  // SW2-SW3: size
    input->wallsOn = (stableSw >> 4) & 0x1;     // SW4: walls
    input->newMaze = (stableSw >> 5) & 1;       // SW5: new labyrinth

    int button = get_btn(); // read and store the current button state

    input->startPressed = button && !previousButton; //detect a new press, the button must be released before another press can be registered.
    previousButton = button; //save the current state for the next check
}

