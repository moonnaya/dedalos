// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins
// --- Aviso de esbirro cercano (cuadro de mensajes del marcador) ---
#define ESB_WARN_TILE		26		// tile de la cara. OJO: el 25 es la hogaza de pan
#define ESB_WARN_RADIUS		3		// radio en tiles (1 = solo las 8 casillas contiguas)
#define DED_TILE		44		// tile de la figura (OJO: choca con el 44 del mapa)
#define DED_PAGE_FRAMES	100
#define DED_FACE		28		// tile de la cara de Dedalo en el marcador

#define HUD_FACE_X		14		// tile X de la cara (el de mas a la derecha)
#define HUD_FACE_Y		11		// tile Y de la cara
#define HUD_MSG_X		20		// columna (en caracteres) del texto
#define HUD_MSG_Y		22		// fila de la primera linea (la segunda es 23)
#define HUD_MSG_ATTR	66		// atributo de las letras
#define HUNGER_SECONDS	10		// segundos por cada punto de hambre
#define MIN_PANT		15
#define MIN_X			14
#define MIN_Y			1
#define MIN_SPEED		4		// px por frame (el jugador va a 3)
#define MIN_STUN_SECS	10
// --- Minotauro: tabla de apariciones ---
#define MIN_NUM			5
#define MIN_SLOT		2		// hueco de enemigo (0-2) que usa; dejalo vacio en esas pantallas
#define MIN_M			malotes [min_pant [min_cur] * MAX_ENEMS + MIN_SLOT]
#define SOULS_NEEDED	14		// almas que hay que liberar
#define MIN_WARN_RADIUS		7		// radio de aviso del minotauro (en tiles)
unsigned char music_song;
unsigned char souls_say = 0;
unsigned char min_pant[5]  = { 15, 4, 23, 17, 29 };
unsigned char min_x[5]     = { 14, 14, 13, 12, 9 };
unsigned char min_y[5]     = { 1, 1, 6, 9, 4 };
unsigned char min_spd[5]   = { 2, 3, 3, 4, 4 };		// px por frame (el jugador va a 3)
unsigned char min_stun[5]  = { 4, 4, 3, 2, 1 };		// segundos aturdido
unsigned char min_chase[5] = { 1, 0, 0, 1, 1 };		// 1 persigue, 0 patrulla
unsigned char min_retry[5] = { 0, 1, 1, 1, 1 };		// 1: si sales sin pararlo, vuelve a salir
unsigned char min_done = 0;		// bit i = aparicion i completada
unsigned char min_state = 0;	// 0 no activo, 1 armado, 2 activo, 3 aturdido, 4 terminadas
unsigned char min_cur = 0, min_hit = 0;
unsigned char min_dir = 2, min_t = 0, min_say = 0;	// 0 abajo, 1 arriba, 2 izq, 3 der
unsigned char min_i, min_d, min_c, min_nd, min_tx, min_ty, min_px, min_py, min_dist, min_best;
unsigned char hunger_sec = 0;
unsigned char hud_ch[2] = {0, 0};
unsigned char hud_k;
unsigned char ax_lx, ax_ly;		// ultima casilla libre por la que paso el hacha

unsigned char esb_warn = 0;
unsigned char esb_i, esb_t, esb_now, esb_px, esb_py, esb_dx, esb_dy, esb_r;

unsigned char action = 1;   //0 -> nada
                            //1 -> pan
                            //2 -> escudo
                            //3 -> hacha
unsigned char bread = 99;
unsigned char cuentafaps = 0;
unsigned char segundos = 0;
unsigned char sun_position = 0;
unsigned char previous_night_mode = 0;
unsigned char hungry = 99;
unsigned char eat = 0;

typedef struct {
    unsigned char pant;
    unsigned char pos;
} MARKED_TILE;

MARKED_TILE bread_tiles [100];
unsigned char door_pant[2] = { 20, 29 };
unsigned char door_pos[2]  = { 73, 58 };   // y*15 + x: (13,4) y (13,3)

unsigned char min_face = 0;		// 0 = mira a la izquierda, 1 = a la derecha (ultimo lado horizontal)

typedef struct {
    unsigned char action;
    unsigned char used,in_floor;
    unsigned char tile;
    unsigned char old_tile;
    unsigned char pant;
    unsigned char x,y;
} OBJECT;

#define AXE_TILE 33
unsigned char obj_tile[6] = { 0, 32, 33, 36, 37, 0 };

OBJECT objects[6];
unsigned char total_objects = 0;
unsigned char object_index = 0;

// Los Dedalos (0-3; el 4 y el 5 solo tienen mensaje: el del minotauro y el
// de las almas). Un array por campo, no un struct: ded_pos [i] es mucho
// menos codigo que ded [i].pos (sin multiplicar i por el tamano del struct).
// Solo ded_visitado cambia: lo demas son tablas fijas.
unsigned char ded_pant [4]  = { 12, 14, 9, 5 };				// pantalla (255 = sin usar)
unsigned char ded_pos [4]   = { 28, 123, 118, 54 };			// y*15 + x dentro de la pantalla
unsigned char ded_obj [4]   = { 2, 3, 1, 4 };				// indice en objects[]: hacha, llave azul, escudo, llave amarilla
unsigned char ded_almas [4] = { 0, 0, SOULS_NEEDED, 0 };	// almas que hay que liberar antes de que aparezca
unsigned char ded_visitado [4];
unsigned char *ded_msg [6] = {								// paginas de 18 car. (9 + 9)
	"EL HACHA LIBERA   LAS ALMASDE LOS   POSEIDOS.LIBERA 14ALMAS             ",
	"LA LLAVE DE LA    BESTIA.  CUIDA TUSESPALDAS          ",
	"EL ESCUDODETECTA  EL       CORAZON  DE LA    BESTIA Y LA       DETIENE  CUIDADO  VIENE PORTU       IZQUIERDA",
	"LA LLAVE DE LA    LIBERTAD Y MUERTE ",
	"HUYE              ",
	"ALMAS    LIBERADAS"
};
unsigned char ded_cur = 0, ded_t = 0, ded_page = 0;
unsigned char ded_a, ded_b;
unsigned char ded_n;			// el Dedalo que mira ded_here
unsigned char maze_o;			// maze_set: 1 abre, 0 cierra

// El laberinto se abre al conseguir la llave amarilla (ultimo Dedalo)
unsigned char maze_pant[5] = { 23, 22, 17, 29, 29 };
unsigned char maze_pos[5]  = { 78, 127, 131, 18, 102 };   // y*15 + x: (3,5) (7,8) (11,8) (3,1) (12,6)
unsigned char maze_open[5] = { 7, 17, 7, 7, 7 };          // suelo que queda al abrir
