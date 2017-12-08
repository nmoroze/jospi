#include <stdio.h>
#include <stdint.h>

#define BUF_LEN 4096
uint8_t buff[BUF_LEN];

int main() {
	int buff_len;
	int b16_len;

	printf("\"");
	int i;
	while ((buff_len = fread(buff, 1, BUF_LEN, stdin))) {
		for(i = 0; i < buff_len; i++) {
			printf("\\x%x", *(buff + i));
		}
	}
	printf("\",\n");

	return 0;
}
