// MTE MK1 (la Churrera) v5.0
// Copyleft 2010-2014, 2020 by the Mojon Twins

// zx0.h
// ZX0 decompressor: "standard" decoder by Einar Saukas & Urusergi (68
// bytes), BSD-3. It was aPLib (aplib.h); everything packed (the fixed
// screens) is packed with zx0 now (compile.bat).

#asm
		; HL: source (compressed data), DE: destination
		; (depack: the name the engine calls it by)
	.depack
		ld	bc, $ffff
		push	bc
		inc	bc
		ld	a, $80
	.dzx0s_literals
		call	dzx0s_elias
		ldir
		add	a, a
		jr	c, dzx0s_new_offset
		call	dzx0s_elias
	.dzx0s_copy
		ex	(sp), hl
		push	hl
		add	hl, de
		ldir
		pop	hl
		ex	(sp), hl
		add	a, a
		jr	nc, dzx0s_literals
	.dzx0s_new_offset
		pop	bc
		ld	c, $fe
		call	dzx0s_elias_loop
		inc	c
		ret	z
		ld	b, c
		ld	c, (hl)
		inc	hl
		rr	b
		rr	c
		push	bc
		ld	bc, 1
		call	nc, dzx0s_elias_backtrack
		inc	bc
		jr	dzx0s_copy
	.dzx0s_elias
		inc	c
	.dzx0s_elias_loop
		add	a, a
		jr	nz, dzx0s_elias_skip
		ld	a, (hl)
		inc	hl
		rla
	.dzx0s_elias_skip
		ret	c
	.dzx0s_elias_backtrack
		add	a, a
		rl	c
		rl	b
		jr	dzx0s_elias_loop
#endasm

#ifdef MODE_128K
	void get_resource (unsigned char n, unsigned int destination) {
		ram_page = resources [n].ramPage; 
		ram_address = resources [n].ramOffset;
		ram_destination = destination;
		#asm	
			di
			ld a, (_ram_page)
			ld b, a
			call SetRAMBank
			
			ld hl, (_ram_address)
			ld de, (_ram_destination)
			call depack
			
			ld b, 0
			call SetRAMBank
			ei
		#endasm
	}
#else
	#ifdef COMPRESSED_LEVELS	
		void unpack (unsigned int address, unsigned int destination) {
			ram_address = address; ram_destination = destination;
			#asm
				ld hl, (_ram_address)
				ld de, (_ram_destination)
				call depack
			#endasm
		}
	#endif
#endif
		