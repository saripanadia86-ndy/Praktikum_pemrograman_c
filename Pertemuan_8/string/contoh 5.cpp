#include <iostream>
#include <string>

int main () {
	std::string s = "Belajar";
	s += " c++";
	s.insert(0, ">> ") ;
	std::cout << "Awal        : " << s << '\n';
	
	std::cout << "substr(3, 7): " << s.substr(3, 7) << '\n';
	
	std::size_t pos =s.find("C++");
	if (pos != std::string::npos) {
		std::cout << "C++ ditemukan di indeks " << pos << '\n';
		s.replace(pos, 3, "python");
	}
	std::cout << "Setelah erase: " << s << '\n';
	
	s.erase(0, 3);
	std::cout << "Setelah erase    : " << s << '\n';
	std::cout << "rfind('a')       : " << s.rfind('a') << '\n';
	std::cout << "find('z')        : " << s.find('z') << " (npos)\n";
	
	if (s.compare("Belajar Pyhton Modern") == 0) {
		std::cout << "Isi string sama dengan pembanding.\n";
	}
	return 0;
}