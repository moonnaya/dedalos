// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins

unsigned char map_b;

// Un tile en el marcador (_x, _y, _t; filas 10-11 de tiles, fuera del mapa).
// No usa update_tile: con _y = 11 escribiria fuera de map_attr (150 bytes).
#define hud_tile() draw_invalidate_coloured_tile_gamearea ()

void print_number_wan (void) {
  // decenas y unidades (0-99) restando: sin dividir (la division es una
  // rutina de la libreria de 160 bytes)
  rda = 16; rdb = index;
  while (rdb >= 10) { rdb -= 10; rda ++; }
  rdb += 16;
  #asm
      ; enter:  A = row position (0..23)
      ;         C = col position (0..31/63)
      ;         D = pallette #
      ;         E = graphic #

      ld  a, (_rda)
      ld  e, a

      ld  a, (__n)
      ld  d, a
      
      ld  a, (__x)
      ld  c, a

      ld  a, (__y)

      call SPPrintAtInv

      ld  a, (_rdb)
      ld  e, a

      ld  a, (__n)
      ld  d, a
      
      ld  a, (__x)
      inc a
      ld  c, a

      ld  a, (__y)

      call SPPrintAtInv
  #endasm
}

// --- El mapa. Las funciones no llevan parametros: con ellos, sccz80 hace
// mucho codigo en cada llamada y en cada acceso. Van en globales:
//   gp_scr, gp_pos   una pantalla y una posicion en ella (y * 15 + x)
//   map_i            el indice en el mapa: gp_scr * 150 + gp_pos (map_index)
//   map_t            el tile (map_get lo devuelve tambien; map_set lo escribe)

unsigned char gp_scr, gp_pos, map_t;
unsigned int map_i;
unsigned char *map_p;

// map_i = gp_scr * 150 + gp_pos (150 = 128 + 16 + 4 + 2: sin multiplicar)
void map_index (void) {
	#asm
		ld  a, (_gp_scr)
		ld  l, a
		ld  h, 0
		add hl, hl
		push hl                      ; 2n
		add hl, hl
		push hl                      ; 4n
		add hl, hl
		add hl, hl
		push hl                      ; 16n
		add hl, hl
		add hl, hl
		add hl, hl                   ; 128n
		pop de
		add hl, de
		pop de
		add hl, de
		pop de
		add hl, de                   ; 150n
		ld  a, (_gp_pos)
		ld  e, a
		ld  d, 0
		add hl, de
		ld  (_map_i), hl
	#endasm
}

// el tile de la posicion map_i del mapa (en map_t, y lo devuelve)
unsigned char map_get (void) {
	#asm
		ld  hl, (_map_i)
		ld  c, l                     ; bit 0: el nibble
		srl h
		rr  l
		ld  de, _mapa
		add hl, de
		ld  a, (hl)
		bit 0, c
		jr  nz, map_get_low
		rrca
		rrca
		rrca
		rrca
	.map_get_low
		and 15
		ld  e, a
		ld  d, 0
		ld  hl, _map_tab
		add hl, de
		ld  a, (hl)
		ld  (_map_t), a
		ld  l, a
		ld  h, 0
	#endasm
}

// escribe el tile map_t en la posicion map_i (tiene que existir en el mapa,
// para estar en map_tab)
void map_set (void) {
	for (map_b = 0; map_b < 16; map_b ++) if (map_tab [map_b] == map_t) break;
	map_p = mapa + (map_i >> 1);
	if (map_i & 1) *map_p = (*map_p & 0xF0) | map_b;
	else *map_p = (*map_p & 0x0F) | (map_b << 4);
}

// rdx, rdy = gp_pos % 15, gp_pos / 15 (restando: sin dividir)
void pos_xy (void) {
	#asm
		ld  a, (_gp_pos)
		ld  c, 0
	.pos_xy_loop
		cp  15
		jr  c, pos_xy_done
		sub 15
		inc c
		jr  pos_xy_loop
	.pos_xy_done
		ld  (_rdx), a
		ld  a, c
		ld  (_rdy), a
	#endasm
}

void print_hungry() {
      _x = 11;
      _y = 23;
      index = hungry;
      if (hungry > 50) _n = 4;
      else if (hungry > 25) _n = 3;
      else _n = 2;
      print_number_wan();
}

void update_time(void) {
	cuentafaps ++;
	if (cuentafaps == 25) {              // pasa un segundo
        if (min_t) { min_t --; if (min_t == 0 && min_state == 3) min_state = 2; }
		cuentafaps = 0;
		segundos --;
		hunger_sec ++;
		if (hunger_sec >= HUNGER_SECONDS) {
			hunger_sec = 0;
			hungry --;
			print_hungry();
		}
	}
	if (hungry == 0) playing = 0;
}

void print_lifes() {
  rdb = p_life;
  for (rda = 0; rda < 3; rda++) {
      _x = 12 - rda;
      _y = 22;
      if (rdb > 0) {
          _gp_gen = "_";
          _t = 66;
          rdb--;
      } else {
        _t = 0;
        _gp_gen = " ";
      }
      print_str ();
  }
}

void print_object() {
    if (objects[object_index].action == 1) {
      print_bread();
    } else if (objects[object_index].action != 0) {
        _x = 7; _y = 11; _t = objects[object_index].tile; hud_tile ();
    }
}

void next_object() {
    for (rdb = 1; rdb <= 6; rdb++) {
        rdc = object_index + rdb;
        if (rdc >= 6) rdc -= 6;
        if (objects[rdc].action != 0 && objects[rdc].used == 0) {
            action = objects[rdc].action;
            object_index = rdc;
            print_object();
            break;
        }
    }
}

void mark_object_used() {
    for (rda = 0; rda < 6; rda++) {
        if (objects[rda].action == action) {
            objects[rda].used = 1;
            next_object();
            break;
        }
    }
}

// Tiles (izquierdo y derecho) del sol/luna para cada sun_position (0..7)
unsigned char sun_left  [8] = { 19, 20,  0, 24, 22, 23,  0, 21 };
unsigned char sun_right [8] = {  0, 21, 19, 20,  0, 24, 22, 23 };

void print_time(void) {
  if (sun_position < 8) {
    _x = 0; _y = 11; _t = sun_left  [sun_position]; hud_tile ();
    _x = 1; _y = 11; _t = sun_right [sun_position]; hud_tile ();
  }
}

void print_bread() {
  if (bread > 75) {
    _t = 25;
  } else if (bread > 50) {
    _t = 29;
  } else if (bread > 25) {
    _t = 30;
  } else if (bread > 0) {
    _t = 31;
  } else {
    _t = 15;
  }
  _x = 7; _y = 11; hud_tile ();
}

unsigned char esb_ret;
MALOTE *esb_m;			// (un puntero: malotes [enoffs + esb_i] multiplica cada vez)

unsigned char esb_near (void) {
	esb_px = (gpx + 8) >> 4;
	esb_py = (gpy + 8) >> 4;
	esb_ret = 0;

	esb_m = malotes + enoffs;
	for (esb_i = 0; esb_i < MAX_ENEMS; esb_i ++, esb_m ++) {
		esb_t = esb_m->t;
		// tipo 0 = hueco vacio; bit 4 = enemigo muerto
		if ((esb_t & 0x0f) == 0 || (esb_t & 0x10)) continue;

		// radio segun el tipo; con el aviso puesto se exige un tile mas para quitarlo
		esb_r = (((esb_t & 0x0f) == 8) ? MIN_WARN_RADIUS : ESB_WARN_RADIUS) + (esb_warn != 0);

		esb_dx = (esb_m->x + 8) >> 4;
		if (esb_dx >= esb_px) esb_dx -= esb_px; else esb_dx = esb_px - esb_dx;
		esb_dy = (esb_m->y + 8) >> 4;
		if (esb_dy >= esb_py) esb_dy -= esb_py; else esb_dy = esb_py - esb_dy;

		if (esb_dx <= esb_r && esb_dy <= esb_r) {
			if ((esb_t & 0x0f) == 8) return 2;     // minotauro: tiene prioridad
			esb_ret = 1;
		}
	}
	return esb_ret;
}

// Cuadro de mensajes del marcador: cara + 2 lineas de 9 caracteres.
// hud_s = texto (los huecos que falten hasta 18 se rellenan con espacios),
// o 0 para borrar. hud_face = tile de la cara, 0 = sin cara.
unsigned char *hud_s;
unsigned char hud_face;
void hud_msg (void) {
	_x = HUD_FACE_X; _y = HUD_FACE_Y; _t = hud_face; hud_tile ();
	hud_ch[1] = 0;
	for (hud_k = 0; hud_k < 18; hud_k ++) {
		hud_ch[0] = 32;
		if (hud_s && *hud_s) { hud_ch[0] = *hud_s; hud_s ++; }
		_x = HUD_MSG_X + hud_k; _y = HUD_MSG_Y;
		if (hud_k >= 9) { _x -= 9; _y ++; }
		if (hud_ch[0] == 32) _t = 0; else _t = HUD_MSG_ATTR;
		_gp_gen = hud_ch;
		print_str ();
	}
}

void esb_update_warning (void) {
	if (ded_t) return;                  // no pisar el mensaje de Dedalo
	esb_now = esb_near ();
	if (esb_now != esb_warn) {          // solo se pinta al cambiar de estado
		esb_warn = esb_now;
		if (esb_warn == 2) { hud_s = "         MOOOOOH  "; hud_face = 39; beep_fx (5);}
		else if (esb_warn) { hud_s = "         AAAAHRG!"; hud_face = ESB_WARN_TILE; beep_fx (5);}
		else { hud_s = 0; hud_face = 0; }
		hud_msg ();
	}
}

// El jugador coge el objeto rdn (del suelo, o se lo da un Dedalo), y se lo
// equipa: su icono en el marcador
void give_object (void) {
    objects[rdn].used = 0;
    objects[rdn].in_floor = 0;
    if (objects[rdn].action == 3) p_ammo = 1;
    action = objects[rdn].action;
    object_index = rdn;
    print_object();
    update_vision = 1;
	beep_fx(9);
}

void ded_print_page(void) {
    hud_s = ded_msg[ded_cur] + (ded_page << 4) + (ded_page << 1);   // * 18
    hud_face = DED_FACE;
    hud_msg ();
}

// el Dedalo ded_cur empieza a hablar: su primera pagina
void ded_say (void) {
    ded_page = 0;
    ded_t = DED_PAGE_FRAMES;
    ded_print_page ();
}

void ded_solid(void) {
    for (ded_n = 0; ded_n < 4; ded_n++)
        if (ded_here ()) {
            map_attr[ded_pos[ded_n]] = 8;
		}
}

// casilla bloqueada (pared o fuera de pantalla): la casilla (rdx, rdy)
unsigned char min_blocked (void) {
	if (rdx > 14 || rdy > 9) return 1;
	gp_scr = n_pant; gp_pos = (rdy << 4) - rdy + rdx; map_index ();
	return behs [map_get ()] == 8;
}

// mueve 1 px en la direccion min_sd si la casilla de delante esta libre
unsigned char min_sd;
unsigned char min_step (void) {
	min_tx = _en_x; min_ty = _en_y;
	if (min_sd == 0) min_ty += 16;
	else if (min_sd == 1) min_ty --;
	else if (min_sd == 2) min_tx --;
	else min_tx += 16;
	rdx = min_tx >> 4; rdy = min_ty >> 4;
	if (min_blocked ()) return 0;
	if (min_sd == 0) _en_y ++;
	else if (min_sd == 1) _en_y --;
	else if (min_sd == 2) _en_x --;
	else _en_x ++;
	return 1;
}

// persecucion (min_chase = 1): en el centro de cada casilla elige la salida libre
// que mas acerca al jugador. Patrulla (0): la primera salida libre a partir de un
// punto que cambia con el contador. Ninguna da la vuelta salvo en un callejon.
void min_move (void) {
	for (min_i = 0; min_i < min_spd [min_cur]; min_i ++) {
		if (((_en_x | _en_y) & 15) == 0) {
			min_px = (gpx + 8) >> 4; min_py = (gpy + 8) >> 4;
			min_best = 255; min_nd = min_dir ^ 1;
			for (min_d = 0; min_d < 4; min_d ++) {
				if (min_chase [min_cur]) min_c = min_d;
				else min_c = (min_d + maincounter) & 3;
				if (min_c == (min_dir ^ 1)) continue;
				min_tx = _en_x >> 4; min_ty = _en_y >> 4;
				if (min_c == 0) min_ty ++;
				else if (min_c == 1) min_ty --;
				else if (min_c == 2) min_tx --;
				else min_tx ++;
				rdx = min_tx; rdy = min_ty;
				if (min_blocked ()) continue;
				if (min_chase [min_cur]) {
					if (min_tx > min_px) min_dist = min_tx - min_px; else min_dist = min_px - min_tx;
					if (min_ty > min_py) min_dist += min_ty - min_py; else min_dist += min_py - min_ty;
					if (min_dist < min_best) { min_best = min_dist; min_nd = min_c; }
				} else { min_nd = min_c; break; }
			}
			min_dir = min_nd;
		}
		min_sd = min_dir; min_step ();
	}
}

// 1 si el minotauro esta delante del jugador (segun hacia donde mira)
unsigned char min_front (void) {
	if (previous_direction == 0) return _en_y > gpy;
	if (previous_direction == 1) return _en_y < gpy;
	if (previous_direction == 2) return _en_x < gpx;
	return _en_x > gpx;
}

void ded_update(void) {
    if (min_say) {                       // el minotauro choco con el escudo: Dedalo avisa
        min_say = 0;
        ded_cur = 4; ded_say ();
        return;
    }
    if (souls_say) {                     // almas liberadas: fuera los esbirros y avisa Dedalo
        souls_say = 0;
        for (rda = 0; rda < 90; rda++)   // 30 pantallas x 3 huecos
            if ((malotes[rda].t & 15) != 8) malotes[rda].t |= 16;   // marcados como muertos
        enems_load ();                   // quita los de la pantalla actual
        update_vision = 1;               // por si aparece Dedalo en esta pantalla
        ded_cur = 5; ded_say ();
		beep_fx(8);
        return;
    }
    if (ded_t) {                         // mensaje en curso
        ded_t--;
        if (ded_t == 0) {
            ded_page++;
            if (ded_msg[ded_cur][(ded_page << 4) + (ded_page << 1)] == 0) {
                hud_s = 0; hud_face = 0; hud_msg ();
                esb_warn = 0;            // que el aviso de esbirro pueda volver
            } else {
                ded_t = DED_PAGE_FRAMES;
                ded_print_page();
            }
        }
        return;
    }
    // posicion del jugador en tiles
    ded_a = (gpx + 8) >> 4;
    ded_b = (gpy + 8) >> 4;
    for (ded_cur = 0; ded_cur < 4; ded_cur++) {
        ded_n = ded_cur;
        if (ded_here ()) {
            // adyacente (incluye diagonales) a la casilla de Dedalo
            gp_pos = ded_pos[ded_cur]; pos_xy ();
            rda = ded_a + 1 - rdx;
            rdb = ded_b + 1 - rdy;
            if (rda <= 2 && rdb <= 2) {
                ded_visitado[ded_cur] = 1;
                map_attr[ded_pos[ded_cur]] = 0;
                // dar el objeto (y equiparlo)
                rdn = ded_obj[ded_cur];
                give_object ();
                if (rdn == 4) { maze_o = 1; maze_set (); }   // llave amarilla: se abre el laberinto
                if (rdn == 1) { min_state = 1; min_cur = 0; beep_fx (3); }
                // punto seguro
                safe_point.pant = n_pant;
                safe_point.x = ded_a;
                safe_point.y = ded_b;
                safe_point.direction = previous_direction;
                ded_say ();              // (give_object redibuja: sin la figura)
                return;
            }
        }
    }
    ded_cur = 0;
}

void door_check (void) {
	if (action < 4 || action > 5) return;
	rda = action - 4;                                  // 0 azul, 1 amarilla
	if (door_pant[rda] != n_pant) return;
	gp_scr = n_pant; gp_pos = door_pos[rda]; map_index ();
	if (map_get () == 7) return;                        // ya abierta
	pos_xy (); rdb = rdx; rdc = rdy;                    // tile de la puerta
	rdx = (gpx + 8) >> 4; rdy = (gpy + 8) >> 4;        // tile del jugador
	if ((rdx == rdb && (rdy + 1 == rdc || rdy == rdc + 1)) ||
	    (rdy == rdc && (rdx + 1 == rdb || rdx == rdb + 1))) {
		map_t = 7; map_set ();                            // abierta para siempre
		_x = rdb; _y = rdc; _t = 7; _n = 0;
		update_tile ();
		mark_object_used ();                           // gasta la llave
		update_vision = 1;
		beep_fx(8);
	}
}

// maze_o = 1: abre los pasos nuevos; maze_o = 0: los vuelve a cerrar (pared = tile 1)
void maze_set (void) {
	for (rda = 0; rda < 5; rda ++) {
		gp_scr = maze_pant[rda]; gp_pos = maze_pos[rda]; map_index ();
		if (maze_o) map_t = maze_open[rda]; else map_t = 1;
		map_set ();
	}
}