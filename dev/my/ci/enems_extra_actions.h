// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins
// esbirro (tipo 1): si va hacia la izquierda usa los sprites 3-4 (celdas 2-3); si no, los 1-2
if (_en_t == 1 && _en_mx) {
	if (_en_mx < 0) en_an_base_frame [enit] = 2;
	else en_an_base_frame [enit] = 0;
}