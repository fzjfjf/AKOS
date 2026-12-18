#include "../../clangh/utilities/utilities.h"

#include <keyboard.h>
#include "../../clangh/stdlib/kstdlib.h"
#include "idt.h"

void sl(int argc, char **argv)
{
	kclear_vga_buffer();

	static char voz[2001] = "                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"      ====        ________                ___________                           "
							"  _D _|  |_______/        \\__I_I_____===__|_________|                          "
							"   |(_)---  |   H\\________/ |   |        =|___ ___|                            "
							"   /     |  |   H  |  |     |   |         ||_| |_||                             "
							"  |      |  |   H  |__--------------------| [___] |                             "
							"  | ________|___H__/__|_____/[][]~\\_______|       |                            "
							"  |/ |   |-----------I_____I [][] []  D   |=======|__                           "
							"__/ =| o |=-~~\\  /~~\\  /~~\\  /~~\\ ____Pl__|___________                      "
							" |/-=|___|=    ||    ||    ||    |_____/~\\___/                                 "
							"  \\_/      \\_O=====O=====O=====O_/      \\_/                                  "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                "
							"                                                                                ";

	// address8 vga = (address8)VGA_ADDRESS;
	//
	//
	// for (int i = 0; i < 2000; i++) {
	// 	*vga = voz[i];
	// 	vga++;
	// 	*vga = VGA_WHITE_ON_BLACK;
	// 	vga++;
	// }

	kprint(voz);


	while (1) { // NOLINT
		__asm__ volatile("hlt");
	}
}


void zemo(int argc, char *argv[]) { kprint("Zemo, KONJSKI KURAC\n"); }

void pause(uint64_t ms)
{
	uint64_t t = millis();
	while (millis() - t < ms) {
		asm volatile("hlt");
	}
}

void pauses(int s) { pause(s * 1000); }

void stack_breaker()
{
	__attribute__((unused)) int arr[100000000];
	__attribute__((unused)) int arr1[100000000];
	__attribute__((unused)) int arr2[100000000];
	__attribute__((unused)) int arr3[100000000];
	__attribute__((unused)) int arr4[100000000];
	__attribute__((unused)) int arr5[100000000];
	__attribute__((unused)) int arr6[100000000];
	__attribute__((unused)) int arr7[100000000];
	__attribute__((unused)) int arr8[100000000];
	__attribute__((unused)) int arr9[100000000];
	__attribute__((unused)) int arr10[100000000];
	__attribute__((unused)) int arr11[100000000];
}

void panic_or_continue(const char *msg)
{
	kprintf("\n(p)anic or (c)ontinue? ");

	char c;
label:
	do {
		c = kgetchar_nb();
	} while (c == '\0');

	if (c == 'p') {
		POKE_PTR(msg);
		kpanic();
	} else if (c == 'c') {
		kprint("\n");
		return;
	} else {
		goto label;
	}
}

void echo(int argc, char **argv)
{
	int start = 1;

	if (argc > 1 && kstrcmp(argv[1], "-n"))
		start = 2;

	for (int i = start; i < argc; i++) {
		if (i > start)
			kputc(' ');
		kprint(argv[i]);
	}

	if (start == 1)
		kputc('\n');
}

void salgija_simulator(int argc, char **argv)
{
	kprintf("mo-mo-momak, evo evo, nije ti to od ahlaka. ahlaki zemime\n");
}
