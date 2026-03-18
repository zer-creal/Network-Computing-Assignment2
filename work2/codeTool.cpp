#include"codeTool.h"


bool is_equal(double a, double b) {
	double eps = 10e-6;
	return abs(a - b) < 10e-6;
}


/*
* @brief  RS232C 7-bit 编码：字符 → 电压序列, 直接采用ASCII码的二进制的位代表逻辑位
* @param volts      输出电压序列
* @param volts_size 输出数组最大容量
* @param msg 信息
* @param size 信息字符的多少
*/
int rs232c_encode(double* volts, int volts_size, const char* msg, int size) {
	if (!volts || !msg || volts_size <= 0 || size <= 0) {
		return 0;
	}
	int blank_cnt = volts_size / size - ALLDIGITCOUNT;
	if (blank_cnt < 0) {
		return 0;
	}

	for (int k = 0;k < size && volts_size > 0;k++) {
		char c = *(msg++);

		for (int i = 0;i < blank_cnt && volts_size > 0;i++) {
			*volts = Volt[1];
			volts++;
			volts_size--;
		}
		
		if (volts_size > 0) {
			*volts = Volt[0];
			volts++;
			volts_size--;
		}
		
		for (int i = 0;i < DATA_DIGIT && volts_size > 0;i++) {
			*volts = Volt[c & 1];
			volts++;
			volts_size--;
			c >>= 1;
		}
		
		if (volts_size > 0) {
			*volts = Volt[1];
			volts++;
			volts_size--;
		}
	}

	for (int i = 0;i < blank_cnt && volts_size > 0;i++) {
		*volts = Volt[1];
		volts++;
		volts_size--;
	}

	return 1;
}

/*
* @brief  RS232C 7-bit 解码：电压序列 → 字符
* @param volts      电压序列
* @param volts_size 数组最大容量
* @param msg 输出信息
* @param size 信息字符的多少
*/
int rs232c_decode(char* msg, int size, const double* volts, int volts_size) {
	int cnt = 0;
	int pos = 0;
	
	if (!msg || !volts || size <= 0 || volts_size <= 0) {
		return 0;
	}
	
	while (pos < volts_size && cnt < size) {
		while (pos < volts_size && is_equal(volts[pos], Volt[1])) {
			pos++;
		}

		if (pos >= volts_size) break;

		if (!is_equal(volts[pos], Volt[0])) {
			pos++;
			continue;
		}
		
		pos++;
		
		char c = 0;
		for (int j = 0;j < DATA_DIGIT && pos < volts_size;j++) {
			if (is_equal(volts[pos], Volt[1])) {
				c += (1 << j);
			}
			pos++;
		}
		
		if (pos < volts_size) {
			pos++;
		}
		
		*(msg++) = c;
		cnt++;
	}
	return cnt;
}