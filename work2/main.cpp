#include"codeTool.h"
//#define DEBUG

void test()
{ 
	double* test;
	std::string str;
	int test_blank = 3;
	std::cin >> str;

	int allvoltcnt = (test_blank + ALLDIGITCOUNT) * str.length() + ALLDIGITCOUNT;
	test = new double[allvoltcnt];

	rs232c_encode(test, allvoltcnt, (char*)str.c_str(), str.length());

	char* res = new char[str.length() + 1];
	res[str.length()] = '\0';

	int x = rs232c_decode(res, str.length(), test, allvoltcnt);
	std::cout << x << std::endl;
	std::cout << "res:" << res << std::endl;
	std::string s(res);
	std::cout << s.length() << std::endl;
}

int main()
{
#ifdef DEBUG
	test();
#endif
	std::string str;

	std::cout << "Please enter English characters: " << std::endl;
	std::cin >> str;
	std::cout << std::endl;


	// 随机生成空闲位数
	auto seed = std::chrono::high_resolution_clock::now().time_since_epoch().count();
	std::mt19937 rng(seed);
	std::uniform_int_distribution<int> dist(2, 6);

	// 编码部分
	
	int blank = dist(rng);
	int allvoltcnt = (blank + ALLDIGITCOUNT) * str.length() + ALLDIGITCOUNT;
	double* volt_res = new double[allvoltcnt] ;
	rs232c_encode(volt_res, allvoltcnt, (char*)str.c_str(), str.length());
	std::cout << "Voltage sequence:" << std::endl;
	for (int i = 0;i < allvoltcnt;i++) {
		std::cout << volt_res[i] << "V " ;
	}

	// 解码部分
	char* res = new char[str.length() + 1];
	res[str.length()] = '\0';

	std::cout << std::endl;
	int decoded_length = rs232c_decode(res, str.length(), volt_res, allvoltcnt);
	std::cout << std::endl << "Decoded result:" <<
		 res << std::endl;
	std::cout << "Decoded length: " << decoded_length << std::endl;

	// Free memory
	delete[] volt_res;
	delete[] res;

	return 0;
}