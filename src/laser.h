#ifndef _LASER_H_INCLUDED_
#define _LASER_H_INCLUDED_

#include <cstdint>
#include "config.h"

struct Laser {

	static constexpr uint32_t stopped_dt = 60000;

	/// laser ticks / encoder step
	static inline uint32_t get_dt() {
		__disable_irq();
		uint32_t res = dt;
		__enable_irq();
		return res;
	}
	
	static void init();
	
	//static void start();
	static void stop();
	static void process();

	static bool setup_print(uint16_t flash_time);
	static bool setup_pwm(uint16_t pwm);

	static void start_print(const uint8_t* data,uint32_t size);
private:
	static volatile uint32_t dt;
};

#endif /*_LASER_H_INCLUDED_*/