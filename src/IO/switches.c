//----------------
//--- switches ---
//----------------


// Swtiches, reads SW0-SW5 and returns their position as a number
int get_sw(void){
  volatile int *switches = (volatile int *) 0x04000010; // point to the hardware register containing the switch states.
  return *switches & 0x3F;                              // read the register and keep only the lowest six bits (SW0-SW5), SW0 and SW2 is on, binary 000101 (5)
}

// input_update() reads this value through get_sw() (ie 5) and extracts the settings.

// Buttons, reads the button state: 1 if pressed and 0 if released
int get_btn(void){
  volatile int *button = (volatile int *) 0x040000d0; //point to the hardware register containing the button state.
  return *button & 0x1; //read the register and keep only the lowest bits.
}

