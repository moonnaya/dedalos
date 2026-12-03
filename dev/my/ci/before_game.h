// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins
// Solo el pan empieza en el inventario. used = 1 significa "no lo tiene";
// pasa a 0 al recogerlo (ver extra_routines.h)

min_state = 0; min_cur = 0; min_hit = 0; min_done = 0;
for (rda = 0; rda < MIN_NUM; rda++) malotes [min_pant [rda] * MAX_ENEMS + MIN_SLOT].t = 0;


// restart bread tiles
for (rda = 0; rda < 100; rda++) {
    bread_tiles[rda].pant = 255;
    bread_tiles[rda].pos = 0; 
}

// puertas cerradas: azul = tile 35 (indice 0), amarilla = tile 34 (indice 1)
for (rda = 0; rda < 2; rda++) { gp_scr = door_pant[rda]; gp_pos = door_pos[rda]; map_index (); map_t = 35 - rda; map_set (); }

safe_point.pant = 0;
safe_point.x = 1;
safe_point.y = 1;
safe_point.direction = 0;

bread = 100;
hungry = 99;
segundos = 0;
for (rda = 0; rda < 6; rda++) {
    objects[rda].action = (rda < 5) ? rda + 1 : 0;   // 0 pan,... 4 llave amarilla, 5 vacio
    objects[rda].tile = obj_tile[rda];
    objects[rda].used = (rda != 0);                  // solo el pan empieza en el inventario
    objects[rda].in_floor = 0;
}

total_objects = 5;
object_index = 0;

// los Dedalos: donde estan y lo que dan, en extra_vars.h (tablas fijas)
for (rda = 0; rda < 4; rda++) ded_visitado[rda] = 0;
souls_say = 0;
ded_t = 0;
maze_o = 0; maze_set ();                         // laberinto cerrado
