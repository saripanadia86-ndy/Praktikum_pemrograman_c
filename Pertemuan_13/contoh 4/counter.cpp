#include "counter.h"

static int hitungan = 0;

void tambah() {
	++hitungan;
}
int nilai() {
	return hitungan;
}
void reset() {
	hitungan = 0;
}