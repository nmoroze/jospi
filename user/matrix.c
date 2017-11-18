#include <inc/lib.h>

#define MATRIX_SIZE 3
#define IN_LEN 4
#define TEMP_ADDR ((void*)0xa00000)

static int A[MATRIX_SIZE][MATRIX_SIZE] = 
{
	{ 4,  5, 7}, 
	{ 1, 3, 11}, 
	{51, 6,  3}
}; 

static int IN[IN_LEN][MATRIX_SIZE] = 
{
	{1, 0, 0},
	{0, 1, 0},
	{0, 0, 1},
	{0, 0, 0}
};

static envid_t cells[MATRIX_SIZE+2][MATRIX_SIZE+2];

unsigned
matrixproc(void)
{
	int perm_store;
	int indices = ipc_recv(NULL, TEMP_ADDR, 0);
	envid_t _cells[MATRIX_SIZE+2][MATRIX_SIZE+2];

	int i = indices / (MATRIX_SIZE + 2);
	int j = indices % (MATRIX_SIZE + 2);

	memcpy(_cells, TEMP_ADDR, sizeof(envid_t) * (MATRIX_SIZE + 2) * (MATRIX_SIZE + 2));

	while (1) {
		if (i == 0) {
			// NORTH
			ipc_send(_cells[i+1][j], 0, NULL, 0);
		}
		else if (i == MATRIX_SIZE + 1) {
			// SOUTH
			int32_t output = ipc_recv(NULL, NULL, 0);
			cprintf("%d \n", output);
		}
		else if (j == 0) {
			// WEST
			int32_t input = ipc_recv(NULL, NULL, 0);
			ipc_send(_cells[i][j+1], input, NULL, 0); 
		}
		else if (j == MATRIX_SIZE + 1) {
			// EAST
			ipc_recv(NULL, NULL, 0);
		}
		else {
			// CENTER
			envid_t sender;
			int32_t prev_sum = 1000, component = 10000;
			int prev_sum_rcvd = 0, component_rcvd = 0;

			while (!prev_sum_rcvd || !component_rcvd) {
				int32_t val = ipc_recv(&sender, NULL, 0);
				if (sender == _cells[i-1][j]) {
					prev_sum = val;
					prev_sum_rcvd = 1;
				}
				if (sender == _cells[i][j-1]) {
					component = val;
					component_rcvd = 1;
				}
			}
			ipc_send(_cells[i+1][j], A[i-1][j-1] * component + prev_sum, NULL, 0);
			ipc_send(_cells[i][j+1], component, NULL, 0);
		}
	}
}

void
umain(int argc, char **argv)
{
  int i, id;

	for (int i = 0; i < MATRIX_SIZE+2; i++)
		for (int j = 0; j < MATRIX_SIZE+2; j++)
			cells[i][j] = -1;


	for (int i = 0; i < MATRIX_SIZE+2; i++) {
		for (int j = 0; j < MATRIX_SIZE+2; j++) {

			// skip corners
			if (i == 0 && j == 0) continue;
			if (j == MATRIX_SIZE + 1 && i == 0) continue;
			if (i == MATRIX_SIZE + 1 && j == 0) continue;
			if (i == MATRIX_SIZE + 1 && j == MATRIX_SIZE + 1) continue;

			if ((id = fork()) < 0)
				panic("fork: %e", id);
			if (id == 0)
				matrixproc();
			
			// store envid for reference later
			cells[i][j] = id;
		}
	}

	sys_page_alloc(thisenv->env_id, TEMP_ADDR, PTE_P | PTE_W | PTE_U);
	memcpy(TEMP_ADDR, cells, sizeof(envid_t) * (MATRIX_SIZE + 2) * (MATRIX_SIZE+2));
	for (int i=MATRIX_SIZE+1; i>=0; i--) 
		for (int j=MATRIX_SIZE+1; j>=0; j--)  
			if (cells[i][j] != -1)
				ipc_send(cells[i][j], i * (MATRIX_SIZE + 2) + j, TEMP_ADDR, PTE_P | PTE_U);

	for (int i = 0; i < IN_LEN; i++) 
		for (int j=0; j < MATRIX_SIZE; j++) 
			ipc_send(cells[j+1][0], IN[i][j], NULL, 0);
}

