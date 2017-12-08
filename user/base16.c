#include <stdio.h>
#include <stdint.h>

#define BUF_LEN 4096
uint8_t buff[BUF_LEN];

void b16encode(char *input, int input_len, char *output, int *output_len)
{
	int i;
	for (i = 0; i < input_len; i++) {
		output[2 * i] = (input[i] & 0xF) + 'A';
		output[2 * i + 1] = ((input[i] >> 4) & 0xF) + 'A';
	}

	*output_len = 2 * input_len;
}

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
