#include"codeTool.h"

int main() {
	// 测试解码功能
	std::string test_str = "test";
	int test_blank = 3;
	int allvoltcnt = (test_blank + ALLDIGITCOUNT) * test_str.length() + ALLDIGITCOUNT;
	double* test = new double[allvoltcnt];
	
	// 编码
	rs232c_encode(test, allvoltcnt, (char*)test_str.c_str(), test_str.length());
	
	// 解码
	char* res = new char[test_str.length() + 1];
	res[test_str.length()] = '\0';
	
	int decoded_len = rs232c_decode(res, test_str.length(), test, allvoltcnt);
	std::cout << "解码长度: " << decoded_len << std::endl;
	std::cout << "解码结果: " << res << std::endl;
	std::cout << "预期结果: " << test_str << std::endl;
	
	// 验证结果
	if (std::string(res) == test_str) {
		std::cout << "解码成功!" << std::endl;
	} else {
		std::cout << "解码失败!" << std::endl;
	}
	
	// 释放内存
	delete[] test;
	delete[] res;
	
	return 0;
}