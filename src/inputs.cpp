#include "inputs.h"
#include "main_file.h"

double total_time = 0;
double xpos = 0, ypos = 0;

int cursor = GLFW_CURSOR_NORMAL;
void set_cursor(int mode) { glfwSetInputMode(main_window, GLFW_CURSOR, cursor = mode); }
float key_axis(int positive, int negative) {
	float value = 0;
	if (glfwGetKey(main_window, positive)) value += 1;
	if (glfwGetKey(main_window, negative)) value -= 1;
	return value;
}

unsigned int toggles = 0;
void toggle_on(int bits) { toggles |= bits; }
void toggle_off(int bits) { toggles &= ~bits; }
bool is_any_toggled(int bits) { return toggles & bits; }
bool are_all_toggled(int bits) { return !(~toggles & bits); }