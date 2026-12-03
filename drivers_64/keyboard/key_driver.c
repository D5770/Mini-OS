extern unsigned char inb(unsigned short port);

unsigned char keycode(){
	#define KEY_ESC      27
	#define KEY_CTRL     0x80
	#define KEY_LSHIFT   0x81
	#define KEY_RSHIFT   0x82
	#define KEY_ALT      0x83
	#define KEY_CAPS     0x84
	#define KEY_F1       0x85
	#define KEY_F2       0x86
	#define KEY_F3       0x87
	#define KEY_F4       0x88
	#define KEY_F5       0x89
	#define KEY_F6       0x8A
	#define KEY_F7       0x8B
	#define KEY_F8       0x8C
	#define KEY_F9       0x8D
	#define KEY_F10      0x8E
	#define KEY_NUMLOCK  0x8F
	#define KEY_SCRLOCK  0x90
	#define KEY_F11      0x91
	#define KEY_F12      0x92
	#define KEY_HELL     0x93  // Tecla Windows / Super (scancode 0x5B)

    unsigned char keyResults_list[] = {
        0,          KEY_ESC,     '1',        '2',        '3',        '4',        '5',        '6',
        '7',        '8',         '9',        '0',        '-',        '=',        '\b',       '\t',
        'q',        'w',         'e',        'r',        't',        'y',        'u',        'i',
        'o',        'p',         '[',        ']',        '\n',       KEY_CTRL,   'a',        's',
        'd',        'f',         'g',        'h',        'j',        'k',        'l',        ';',
        '\'',       '`',         KEY_LSHIFT, '\\',       'z',        'x',        'c',        'v',
        'b',        'n',         'm',        ',',        '.',        '/',        KEY_RSHIFT, '*',
        KEY_ALT,    ' ',         KEY_CAPS,   KEY_F1,     KEY_F2,     KEY_F3,     KEY_F4,     KEY_F5,
        KEY_F6,     KEY_F7,      KEY_F8,     KEY_F9,     KEY_F10,    KEY_NUMLOCK,KEY_SCRLOCK,'7',
        '8',        '9',         '-',        '4',        '5',        '6',        '+',        '1',
        '2',        '3',         '0',        '.',        0,          0,          0,          KEY_F11,
        KEY_F12,    0,           0,          KEY_HELL
    };

	if(inb(0x64) &1){
		unsigned char key = inb(0x60);
		if(key <= 91){
			return keyResults_list[key];
		}
	}
	return 0;
}











