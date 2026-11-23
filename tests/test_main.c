
#include "test_utils.h"

int g_failures = 0;
int g_tests = 0;

/* =========================================
   MAIN TEST SUITE
========================================= */

int main(void)
{
	printf("\n====================================\n");
	printf("       PUSH_SWAP TEST SUITE\n");
	printf("====================================\n");

	/* Stack operations */

	test_push();
	test_swap();
	test_rotate();
	test_reverse_rotate();

	/* Sorting algorithms */

	test_simple_sort();
	test_medium_sort();
	test_complex_sort();

	/* Final results */

	printf("\n====================================\n");
	printf("             TEST RESULTS\n");
	printf("====================================\n");

	printf("Total tests: %d\n", g_tests);
	printf("Passed:      %d\n", g_tests - g_failures);
	printf("Failed:      %d\n", g_failures);

	if (g_failures == 0)
		printf("\nALL TESTS PASSED!\n");
	else
		printf("\nSOME TESTS FAILED!\n");

	printf("====================================\n");

	return (g_failures != 0);
}
