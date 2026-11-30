#include <cctype>
#include <iostream>
#include <string>

std::string keBesar(std::string teks) {
	for (char& c : teks) {
		c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
	}
	return teks;
}
std::string keJudul(std::string teks) {
	bool awalkata = true;
	for (char& c : teks) {
		unsigned char u = static_cast<unsigned char>(c);
		if (std::isspace(u)) {
			awalkata = true;
		}else if (awalkata) {
			c = static_cast<char>(std::toupper(u));
			awalkata = false;
		}else {
			c = static_cast<char>(std::tolower(u));
		}
	}
	return teks;
}
int main() {
	std::string judul = "pemrograman string di c++";
	
	std::cout << "Asli         : " << judul << '\n';
	std::cout << "Ke besar     : " << keBesar(judul) << '\n';
	std::cout << "Title        : " << keJudul(judul) << '\n';
	
	return 0;
}