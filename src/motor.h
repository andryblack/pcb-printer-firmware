#ifndef _MOTOR_H_INCLUDED_
#define _MOTOR_H_INCLUDED_

#include <cstdint>

struct Motor {


	static void init();
	static void stop();
	static void set_dir_r();
	static void set_dir_l();
	static void move();
	// target speed: laser ticks / encoder step
	static void set_target_speed(uint32_t speed);
	static void process_PID();
	static void process();
	static bool is_move() { return state == S_MOVE; }
	static bool is_stopped() { return state == S_STOPPED; }

	static void start_write_speed();
	static void setup_PID(float P,float I,float D);
	static void setup_PWM(uint32_t min,uint32_t max);

	static bool has_move_error();
	static uint32_t get_write_speed_pos() { return write_speed_pos; }
	static void set_write_speed_pos(uint32_t p) { write_speed_pos = p; }
private:
	static enum State {
		S_STOPPED,
		S_MOVE,
		S_STOPPING,
	} state;
	static bool write_speed;
	static uint32_t write_speed_pos;
};

#endif /*_MOTOR_H_INCLUDED_*/