#include "controller.h"
#include "encoder.h"
#include "motor.h"
#include "laser.h"
#include "queue.h"
#include "config.h"
#include "stepper.h"

volatile Controller::State Controller::state = Controller::S_NONE;

static volatile bool need_motor_stop = false;


void Controller::move_r( uint32_t speed, int32_t target ) {
	Motor::set_target_speed(speed);
	Encoder::setup_r();
	Encoder::setup_target(target);
	Motor::set_dir_r();
	Motor::move();
}

void Controller::move_l(uint32_t speed, int32_t target ) {
	Motor::set_target_speed(speed);
	Encoder::setup_l();
	Encoder::setup_target(target);
	Motor::set_dir_l();
	Motor::move();
}

void Controller::stop() {
	Motor::stop();
}

static int32_t stop_target = 0;
static const uint8_t* print_data = 0;
static uint32_t print_size = 0;


bool Controller::move( uint32_t speed, int32_t target ) {
	if (state != S_NONE || !Motor::is_stopped() || need_motor_stop) {
		return false;
	}
	if (Encoder::get_pos()>target) {
		move_l(speed,target);
	} else if (Encoder::get_pos() < target) {
		move_r(speed,target);
	}
	return true;
}

bool Controller::move_complete() {
	return Motor::is_stopped() && Stepper::is_stopped();
}

void Controller::start_print() {
	print_t* print = Queue::read();
	print_data = print->data;
	print_size = print->len;
	state = S_MOVE_TO_START;
	if (int32_t(print->start) > Encoder::get_pos()) {
		stop_target = int32_t(print->start) - 1 + int32_t(print->len)*8;
		Encoder::setup_r();
		Encoder::setup_target(int32_t(print->start)-1);
		Motor::set_dir_r();
	} else {
		stop_target = int32_t(print->start) + 1 - int32_t(print->len)*8;
		Encoder::setup_l();
		Encoder::setup_target(int32_t(print->start)+1);
		Motor::set_dir_l();
	}

	Motor::set_target_speed(print->speed);
	Motor::move();
}

void Controller::process() {
	if (need_motor_stop) {
		need_motor_stop = false;
		Motor::stop();
	}
	Laser::process();
	Motor::process();
	bool motor_error = Motor::has_move_error();
	Stepper::process();
	if (state == S_NONE) {
		if (Queue::size && move_complete()) {
			print_t* print = Queue::read();
			if (print->move_y) {
				Stepper::move(Stepper::pos + print->move_y);
				state = S_MOVE_Y;
			} else if (Motor::is_stopped()) {
				start_print();
			}
		}
	} else if (state == S_MOVE_Y) {
		if (Stepper::is_stopped() && Motor::is_stopped() && Queue::size) {
			start_print();
		}
	} else if (state == S_END_PRINT) {
		Motor::stop();
		Queue::pop();
		state = S_NONE;
	} else if (state == S_MOVE_TO_START) {
		if (motor_error) {
			state = S_NONE;
		}
	} else if (state == S_PRINT) {
		if (motor_error) {
			state = S_END_PRINT;
		}
	}
}

void Controller::on_encoder_target_irq() {
	if (state == S_MOVE_TO_START) {
		state = S_PRINT;
		// setup laset
		Laser::start_print(print_data,print_size);
		Encoder::setup_target(stop_target);
	} else if (state == S_PRINT) {
		state = S_END_PRINT;
	} else if (state == S_NONE) {
		need_motor_stop = true;
	}
}