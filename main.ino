#include <avr/sleep.h>

/* Pin module */

/* Interrupt module */

// Setup falling edge pin interrupt
#define x_s_psk(a, pk) \
	attachInterrupt( \
			digitalPinToInterrupt(a), \
	 		pk, \
	 		FALLING \
		)


/* DDR module */

// Configure pin to be the output pin
#define x_l_psk1(a) pinMode(a, OUTPUT)

// Configure pin to be the input pin
#define x_l_psk2(a) pinMode(a, INPUT_PULLUP)

// Output pins
int
x_l_yo[] = {8,9,10,11};

// Iterate over each output pin
#define x_l_yo_pse(pk) do { for (int a=0;a<4;a++) pk(x_l_yo[a]); } while (0)

// Setup output pins
void
x_l_yo_psk() {
	x_l_yo_pse(x_l_psk1);
}


/* Data Register Module */

// Set pin voltage to high
#define x_k_psk1(a) digitalWrite(a, HIGH)

// Set pin voltage to low
#define x_k_psk2(a) digitalWrite(a, LOW)

// Toggle pin voltage
#define x_k_psk3(a) digitalWrite(a, !digitalRead(a))

// Drive all output pins down
void
x_k_yo_psk() {
	x_l_yo_pse(x_k_psk2);
}


/* Timestamp table module */

// Table of timestamps of pin toggling
// [pin,timestamp]
unsigned long
x_a[12] = {0};

// Zero the toggle table
void
x_a_psk() {

for (
	int a = 0;
	a < 12;
	a++
) {
	x_a[a] = 0;
}

}


/* Recording toggler module */

// Toggle pin and record time
void
x_b_psk(
	// Pin
	int a
) {
	x_k_psk3(a);
	
	x_a[a] = millis();
}


/* Conditional recording toggler module */

// Toggle pin under the condition of time passage
void
x_c_psk1(
	// Pin
	int a,
	// Passed time (ms)
	int b
) {
	unsigned long c = millis();
	unsigned long d = x_a[a];
	
if (
	c - d >= b
) {
	x_b_psk(a);
}

}

// Toggle pin if 500ms passed
void
x_c_psk2(
	// Pin
	int a
) {
	x_c_psk1(a, 500);
}

// Different frequency: Pin 8 controller
void
x_c1_psk1() {
	x_c_psk1(8, 1666);
}

// Different frequency: Pin 9 controller
void
x_c2_psk1() {
	x_c_psk1(9, 1000);
}

// Different frequency: Pin 10 controller
void
x_c3_psk1() {
	x_c_psk1(10, 769);
}

// Different frequency: Pin 11 controller
void
x_c4_psk1() {
	x_c_psk1(11, 400);
}


// Conditional [recording toggler] pointer
typedef
void (*x_d_t)();

x_d_t x_d_yo[] = {x_c1_psk1,x_c2_psk1,x_c3_psk1,x_c4_psk1};


// Different-frequency-pin-controller-trigger
void
x_e_psk() {

for (
	int a = 0;
	a < 4;
	a++
) {
	x_d_t b = x_d_yo[a];
	b();
}

}


// Periodic equal frequencies toggler
void
x_f_psk() {
	// Iterate through each pin and toggle it if time passed
	x_l_yo_pse(x_c_psk2);
}


/* Current action module */

typedef
void (* x_m_t)();

// Current action 
volatile
x_m_t
x_m_tmrf = x_e_psk;


/* Current action switcher module */

// State transition
// Different frequencies -> Equal frequencies
// Equal frequencies -> Different frequencies
void
x_n_psk() {

if (
	x_m_tmrf == x_e_psk
) {  
	x_m_tmrf = &x_f_psk;
} else {
	x_m_tmrf = &x_e_psk;
}

}

// Zero and state-transition
void
x_o_psk() {
	x_k_yo_psk();
	x_a_psk();

	x_n_psk();
}


/* Debouncer module */

// Registers for last click time
unsigned long
x_u_tmrf = 0;

// 50ms debounced button click handler
void
x_t_psk() {

	unsigned long a = millis();

if (
	a - x_u_tmrf > 50
) {
	x_o_psk();

	x_u_tmrf = a;
}

}


/* Button pin module */

// Setup button pin registers
void
x_p_psk() {
	x_l_psk2(2);
	
	x_s_psk(2, x_t_psk);
}


/* Sleep mode module */

// Configure sleep mode
#define x_q_psk1() set_sleep_mode(SLEEP_MODE_IDLE)

// Enter sleep mode
#define x_q_psk2() sleep_mode()


// Enter and re-enter sleep mode until time passaged
void
x_q_psk3(
	// Sleep ms
	unsigned long a
) {
	x_q_psk1();

	unsigned long b = millis();

while (
	millis() - b < a
) {
	x_q_psk2();
}

}

/* Concurrency module */

// Justification: performing current action requires non-atomic pointer read

// Dereference action pointer as a critical section and make a call
void
x_r_psk() {
	noInterrupts();
	x_m_t a = x_m_tmrf;
	interrupts();

	a();
}
	

void
setup() {
	x_l_yo_psk();
	x_p_psk();
}

void
loop() { 
	// Perform current action and enter 20ms sleep

	x_r_psk();

	x_q_psk3(20);
}
