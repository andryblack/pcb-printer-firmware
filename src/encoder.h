#ifndef _ENCODER_H_INCLUDED_
#define _ENCODER_H_INCLUDED_

#include <cstdint>

struct Encoder {
	
	static void init();
	static void set_zero();
	static int32_t get_pos();
	static void setup_r();
	static void setup_l();
	// schedule set evt on target pos, event set on interrupt
	static void setup_target(int32_t pos);
};

#endif /*_ENCODER_H_INCLUDED_*/