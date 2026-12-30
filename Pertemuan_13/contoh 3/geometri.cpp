#include "geometri.h"

namespace geometri {
	
double luasLingkaran(double r) {
	return PI * r * r;
}
double kelilingLingkaran(double r) {
	return 2.0 * PI * r;
}
double volumeBola(double r) {
	return (4.0 / 3.0) * PI * r * r * r;
}

}