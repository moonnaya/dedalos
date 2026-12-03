// music.h - Beeper music, made by bbsong2h. Don't edit: convert the songs again.
//
// Player: Phaser1 with synthesised drums, by Shiru, modified by Chris Cowley (Beepola)
// Loops, stops when a key is pressed, border 0.
//
// music_song = MUSIC_...; music_play (); plays a song (interrupts off).

#define MUSIC_S01___DEDALO___TITLE_00		0
#define MUSIC_S02___DEDALO___MENU_00		1

unsigned char music_song;

void music_play (void) {
	#asm
		push	ix
		push	iy
		ld	a, (_music_song)
		add	a, a
		ld	e, a
		ld	d, 0
		ld	hl, mus_songs
		add	hl, de
		ld	a, (hl)
		inc	hl
		ld	h, (hl)
		ld	l, a
		call	mus_start
		pop	iy
		pop	ix
	#endasm
}

#asm
	; Phaser1 Engine, with synthesised drums
	; Original code by Shiru - http://shiru.untergrund.net/
	; Modified by Chris Cowley
.mus_start
		ld   a,(hl)	; Get the loop start pointer
		ld   (mus_pattern_loop_begin),a
		inc  hl
		ld   a,(hl)	; Get the song end pointer
		ld   (mus_pattern_loop_end),a
		inc  hl
		ld   e,(hl)
		inc  hl
		ld   d,(hl)
		inc  hl
		ld   (mus_instrum_tbl),hl
		ld   (mus_current_inst),hl
		add  hl,de
		ld   (mus_pattern_addr),hl
		xor  a
		ld   (mus_pattern_ptr),a	; Set the pattern pointer to zero
		ld   h,a
		ld   l,a
		ld   (mus_note_ptr),hl	; Set the note offset (within this pattern) to 0
.mus_player
		di
		push iy
		ld   a,0
		ld   h,$00
		ld   l,a
		ld   (mus_cnt_1a),hl
		ld   (mus_cnt_1b),hl
		ld   (mus_div_1a),hl
		ld   (mus_div_1b),hl
		ld   (mus_cnt_2),hl
		ld   (mus_div_2),hl
		ld   (mus_out_1),a
		ld   (mus_out_2),a
		jr   mus_main_loop

	; NEXT_PATTERN: select the next pattern in sequence (and loop at PATTERN_LOOP_END)
.mus_next_pattern
		ld   a,(mus_pattern_ptr)
		inc  a
		inc  a
		defb $fe	; CP n
.mus_pattern_loop_end
		defb 0
		jr   nz,mus_no_pattern_loop
		defb $3e	; LD A,n
.mus_pattern_loop_begin
		defb 0
.mus_no_pattern_loop
		ld   (mus_pattern_ptr),a
		ld   hl,$0000
		ld   (mus_note_ptr),hl	; Start of pattern (NOTE_PTR = 0)
.mus_main_loop
		ld   iyl,0	; Set channel = 0
.mus_read_loop
		ld   hl,(mus_pattern_addr)
		ld   a,(mus_pattern_ptr)
		ld   e,a
		ld   d,0
		add  hl,de
		ld   e,(hl)
		inc  hl
		ld   d,(hl)	; Now DE = Start of Pattern data
		ld   hl,(mus_note_ptr)
		inc  hl	; Increment the note pointer and...
		ld   (mus_note_ptr),hl	; ..store it
		dec  hl
		add  hl,de	; Now HL = address of note data
		ld   a,(hl)
		or   a
		jr   z,mus_next_pattern	; select next pattern
		bit  7,a
		jp   z,mus_render	; Play the currently defined note(S) and drum
		ld   iyh,a
		and  $3f
		cp   $3c
		jp   nc,mus_other	; Other parameters
		add  a,a
		ld   b,0
		ld   c,a
		ld   hl,mus_freq_table
		add  hl,bc
		ld   e,(hl)
		inc  hl
		ld   d,(hl)
		ld   a,iyl	; IYL = 0 for channel 1, or = 1 for channel 2
		or   a
		jr   nz,mus_set_note2
		ld   (mus_div_1a),de
		ex   de,hl
		defb $dd,$21	; LD IX,nn
.mus_current_inst
		defw $0000
		ld   a,(ix+$00)
		or   a
		jr   z,mus_l809b
		ld   b,a
.mus_l8098
		add  hl,hl
		djnz mus_l8098
.mus_l809b
		ld   e,(ix+$01)
		ld   d,(ix+$02)
		add  hl,de
		ld   (mus_div_1b),hl
		ld   iyl,1	; Set channel = 1
		ld   a,iyh
		and  $40
		jr   z,mus_read_loop	; No phase reset
		ld   hl,mus_out_1	; Reset phaser
		res  4,(hl)
		ld   hl,$0000
		ld   (mus_cnt_1a),hl
		ld   h,(ix+$03)
		ld   (mus_cnt_1b),hl
		jr   mus_read_loop
.mus_set_note2
		ld   (mus_div_2),de
		ld   a,iyh
		ld   hl,mus_out_2
		res  4,(hl)
		ld   hl,$0000
		ld   (mus_cnt_2),hl
		jp   mus_read_loop
.mus_set_stop
		ld   hl,$0000
		ld   a,iyl
		or   a
		jr   nz,mus_set_stop2
	; Stop channel 1 note
		ld   (mus_div_1a),hl
		ld   (mus_div_1b),hl
		ld   hl,mus_out_1
		res  4,(hl)
		ld   iyl,1
		jp   mus_read_loop
.mus_set_stop2
	; Stop channel 2 note
		ld   (mus_div_2),hl
		ld   hl,mus_out_2
		res  4,(hl)
		jp   mus_read_loop
.mus_other
		cp   $3c
		jr   z,mus_set_stop	; Stop note
		cp   $3e
		jr   z,mus_skip_ch1	; No changes to channel 1
		inc  hl	; Instrument change
		ld   l,(hl)
		ld   h,$00
		add  hl,hl
		ld   de,(mus_note_ptr)
		inc  de
		ld   (mus_note_ptr),de	; Increment the note pointer
		defb $01	; LD BC,nn
.mus_instrum_tbl
		defw $0000
		add  hl,bc
		ld   (mus_current_inst),hl
		jp   mus_read_loop
.mus_skip_ch1
		ld   iyl,$01
		jp   mus_read_loop
.mus_exit_player
		ld   hl,$2758
		exx
		pop  iy
		ei
		ret
.mus_render
		and  $7f
		cp   $76
		jp   nc,mus_drums
		ld   d,a
		exx
		defb $21	; LD HL,nn
.mus_cnt_1a
		defw $0000
		defb $dd,$21	; LD IX,nn
.mus_cnt_1b
		defw $0000
		defb $01	; LD BC,nn
.mus_div_1a
		defw $0000
		defb $11	; LD DE,nn
.mus_div_1b
		defw $0000
		defb $3e	; LD A,n
.mus_out_1
		defb $0
		exx
		ex   af,af
		defb $21	; LD HL,nn
.mus_cnt_2
		defw $0000
		defb $01	; LD BC,nn
.mus_div_2
		defw $0000
		defb $3e	; LD A,n
.mus_out_2
		defb $00
.mus_play_note
	; Read keyboard
		ld   e,a
.mus_key_ld
		xor  a
		in   a,($fe)
.mus_key_or
		or   224
		inc  a
.mus_player_wait_key
		jr   nz,mus_exit_player
		ld   a,e
		ld   e,0
.mus_l8168
		exx
		ex   af,af
		add  hl,bc
		out  ($fe),a
		jr   c,mus_l8171
		jr   mus_l8173
.mus_l8171
		xor  $10
.mus_l8173
		add  ix,de
		jr   c,mus_l8179
		jr   mus_l817b
.mus_l8179
		xor  $10
.mus_l817b
		ex   af,af
		out  ($fe),a
		exx
		add  hl,bc
		jr   c,mus_l8184
		jr   mus_l8186
.mus_l8184
		xor  $10
.mus_l8186
		nop
		jp   mus_l818a
.mus_l818a
		exx
		ex   af,af
		add  hl,bc
		out  ($fe),a
		jr   c,mus_l8193
		jr   mus_l8195
.mus_l8193
		xor  $10
.mus_l8195
		add  ix,de
		jr   c,mus_l819b
		jr   mus_l819d
.mus_l819b
		xor  $10
.mus_l819d
		ex   af,af
		out  ($fe),a
		exx
		add  hl,bc
		jr   c,mus_l81a6
		jr   mus_l81a8
.mus_l81a6
		xor  $10
.mus_l81a8
		nop
		jp   mus_l81ac
.mus_l81ac
		exx
		ex   af,af
		add  hl,bc
		out  ($fe),a
		jr   c,mus_l81b5
		jr   mus_l81b7
.mus_l81b5
		xor  $10
.mus_l81b7
		add  ix,de
		jr   c,mus_l81bd
		jr   mus_l81bf
.mus_l81bd
		xor  $10
.mus_l81bf
		ex   af,af
		out  ($fe),a
		exx
		add  hl,bc
		jr   c,mus_l81c8
		jr   mus_l81ca
.mus_l81c8
		xor  $10
.mus_l81ca
		nop
		jp   mus_l81ce
.mus_l81ce
		exx
		ex   af,af
		add  hl,bc
		out  ($fe),a
		jr   c,mus_l81d7
		jr   mus_l81d9
.mus_l81d7
		xor  $10
.mus_l81d9
		add  ix,de
		jr   c,mus_l81df
		jr   mus_l81e1
.mus_l81df
		xor  $10
.mus_l81e1
		ex   af,af
		out  ($fe),a
		exx
		add  hl,bc
		jr   c,mus_l81ea
		jr   mus_l81ec
.mus_l81ea
		xor  $10
.mus_l81ec
		dec  e
		jp   nz,mus_l8168
		exx
		ex   af,af
		add  hl,bc
		out  ($fe),a
		jr   c,mus_l81f9
		jr   mus_l81fb
.mus_l81f9
		xor  $10
.mus_l81fb
		add  ix,de
		jr   c,mus_l8201
		jr   mus_l8203
.mus_l8201
		xor  $10
.mus_l8203
		ex   af,af
		out  ($fe),a
		exx
		add  hl,bc
		jr   c,mus_l820c
		jr   mus_l820e
.mus_l820c
		xor  $10
.mus_l820e
		dec  d
		jp   nz,mus_play_note
		ld   (mus_cnt_2),hl
		ld   (mus_out_2),a
		exx
		ex   af,af
		ld   (mus_cnt_1a),hl
		ld   (mus_cnt_1b),ix
		ld   (mus_out_1),a
		jp   mus_main_loop

	; DRUMS - Synthesised
.mus_drums
		add  a,a	; On entry A=$75+Drum number (i.e. $76 to $7E)
		ld   b,0
		ld   c,a
		ld   hl,mus_drum_table - 236
		add  hl,bc
		ld   e,(hl)
		inc  hl
		ld   d,(hl)
		ex   de,hl
		jp   (hl)
.mus_drum_tone1
		ld   l,16
		jr   mus_drum_tone
.mus_drum_tone2
		ld   l,12
		jr   mus_drum_tone
.mus_drum_tone3
		ld   l,8
		jr   mus_drum_tone
.mus_drum_tone4
		ld   l,6
		jr   mus_drum_tone
.mus_drum_tone5
		ld   l,4
		jr   mus_drum_tone
.mus_drum_tone6
		ld   l,2
.mus_drum_tone
		ld   de,3700
		ld   bc,$0101
		ld   a,0
.mus_dt_loop0
		out  ($fe),a
		dec  b
		jr   nz,mus_dt_loop1
		xor  16
		ld   b,c
		ex   af,af
		ld   a,c
		add  a,l
		ld   c,a
		ex   af,af
.mus_dt_loop1
		dec  e
		jr   nz,mus_dt_loop0
		dec  d
		jr   nz,mus_dt_loop0
		jp   mus_main_loop
.mus_drum_noise1
		ld   de,2480
		ld   ixl,1
		jr   mus_drum_noise
.mus_drum_noise2
		ld   de,1070
		ld   ixl,10
		jr   mus_drum_noise
.mus_drum_noise3
		ld   de,365
		ld   ixl,101
.mus_drum_noise
		ld   h,d
		ld   l,e
		ld   a,0
		ld   c,a
.mus_dn_loop0
		ld   a,(hl)
		and  16
		or   c
		out  ($fe),a
		ld   b,ixl
.mus_dn_loop1
		djnz mus_dn_loop1
		inc  hl
		dec  e
		jr   nz,mus_dn_loop0
		dec  d
		jr   nz,mus_dn_loop0
		jp   mus_main_loop
.mus_pattern_addr
		defw  $0000
.mus_pattern_ptr
		defb  0
.mus_note_ptr
		defw  $0000

	; Frequency Table
.mus_freq_table
		defw 178,189,200,212,225,238,252,267,283,300,318,337
		defw 357,378,401,425,450,477,505,535,567,601,637,675
		defw 715,757,802,850,901,954,1011,1071,1135,1202,1274,1350
		defw 1430,1515,1605,1701,1802,1909,2023,2143,2270,2405,2548,2700
		defw 2860,3030,3211,3402,3604,3818,4046,4286,4541,4811,5097,5400

	; Synth Drum Lookup Table
.mus_drum_table
		defw mus_drum_tone1,mus_drum_tone2,mus_drum_tone3,mus_drum_tone4,mus_drum_tone5,mus_drum_tone6
		defw mus_drum_noise1,mus_drum_noise2,mus_drum_noise3

; Songs
.mus_songs
		defw	mus_song_0
		defw	mus_song_1

	; 0: 01 - Dedalo - Title_00.bbsong - Abbys of Dedalo - Title (David Sanchez)
.mus_song_0
		defb	0, 28		; Loop start, song length (* 2)
		defw	12			; Size of the instrument table
		defb	0
		defw	20
		defb	0			; Instrument 0
		defb	1
		defw	5
		defb	1			; Instrument 1
		defb	0
		defw	5
		defb	1			; Instrument 2
		defw	mus_s0_p0, mus_s0_p1, mus_s0_p2, mus_s0_p3, mus_s0_p2, mus_s0_p4, mus_s0_p5, mus_s0_p6
		defw	mus_s0_p7, mus_s0_p8, mus_s0_p7, mus_s0_p9, mus_s0_p10, mus_s0_p11
.mus_s0_p0
		defb	189, 2, 161, 137, 118, 3, 166, 137, 4, 168, 149, 4, 161, 137, 4, 166
		defb	137, 118, 3, 168, 149, 4, 161, 137, 4, 168, 149, 4, 161, 137, 118, 3
		defb	166, 137, 4, 168, 149, 4, 161, 137, 4, 166, 137, 118, 3, 168, 149, 4
		defb	166, 137, 118, 3, 168, 149, 118, 3, 161, 135, 118, 3, 166, 135, 4, 168
		defb	147, 4, 161, 135, 4, 166, 135, 118, 3, 168, 147, 4, 166, 135, 4, 168
		defb	147, 4, 161, 135, 118, 3, 166, 135, 4, 168, 147, 4, 161, 135, 4, 166
		defb	135, 118, 3, 168, 147, 4, 166, 135, 118, 3, 168, 147, 118, 3, 0
.mus_s0_p1
		defb	189, 2, 161, 132, 118, 3, 166, 132, 4, 168, 144, 4, 161, 132, 4, 166
		defb	132, 118, 3, 168, 144, 4, 161, 132, 4, 168, 144, 4, 161, 132, 118, 3
		defb	166, 132, 4, 168, 144, 4, 161, 132, 4, 166, 132, 118, 3, 168, 144, 4
		defb	166, 132, 118, 3, 168, 144, 118, 3, 161, 133, 118, 3, 166, 133, 4, 168
		defb	145, 4, 161, 133, 4, 166, 133, 118, 3, 168, 145, 4, 166, 133, 4, 168
		defb	145, 4, 161, 133, 118, 3, 166, 133, 4, 168, 145, 4, 161, 133, 4, 166
		defb	133, 118, 3, 168, 145, 4, 169, 133, 118, 3, 171, 145, 118, 3, 0
.mus_s0_p2
		defb	189, 4, 168, 137, 118, 3, 190, 137, 4, 190, 149, 4, 190, 137, 4, 190
		defb	137, 118, 3, 190, 149, 4, 166, 137, 4, 168, 149, 4, 169, 137, 118, 3
		defb	190, 137, 4, 190, 149, 4, 168, 137, 4, 190, 137, 118, 3, 190, 149, 4
		defb	166, 137, 118, 3, 190, 149, 118, 3, 168, 135, 118, 3, 190, 135, 4, 190
		defb	147, 4, 190, 135, 4, 190, 135, 118, 3, 190, 147, 4, 190, 135, 4, 190
		defb	147, 4, 190, 135, 118, 3, 190, 135, 4, 190, 147, 4, 190, 135, 4, 190
		defb	135, 118, 3, 190, 147, 4, 166, 135, 118, 3, 168, 147, 118, 3, 0
.mus_s0_p3
		defb	189, 4, 169, 132, 118, 3, 190, 132, 4, 190, 144, 4, 190, 132, 4, 168
		defb	132, 118, 3, 190, 144, 4, 190, 132, 4, 190, 144, 4, 171, 132, 118, 3
		defb	190, 132, 4, 169, 144, 4, 190, 132, 4, 190, 132, 118, 3, 190, 144, 4
		defb	169, 132, 118, 3, 171, 144, 118, 3, 173, 133, 118, 3, 190, 133, 4, 190
		defb	145, 4, 190, 133, 4, 190, 133, 118, 3, 190, 145, 4, 190, 133, 4, 190
		defb	145, 4, 189, 2, 157, 133, 118, 3, 157, 133, 4, 169, 145, 4, 157, 133
		defb	4, 157, 133, 118, 3, 169, 145, 4, 157, 133, 118, 3, 169, 145, 118, 3
		defb	0
.mus_s0_p4
		defb	189, 4, 169, 132, 118, 3, 190, 132, 4, 190, 144, 4, 190, 132, 4, 168
		defb	132, 118, 3, 190, 144, 4, 190, 132, 4, 190, 144, 4, 171, 132, 118, 3
		defb	190, 132, 4, 169, 144, 4, 190, 132, 4, 190, 132, 118, 3, 190, 144, 4
		defb	169, 132, 118, 3, 171, 144, 118, 3, 173, 133, 118, 3, 190, 133, 4, 190
		defb	145, 4, 190, 133, 4, 190, 133, 118, 3, 190, 145, 4, 190, 133, 4, 190
		defb	145, 4, 189, 2, 161, 133, 118, 3, 157, 133, 4, 156, 145, 4, 157, 133
		defb	4, 159, 133, 118, 3, 161, 145, 4, 164, 133, 118, 3, 166, 145, 118, 3
		defb	0
.mus_s0_p5
		defb	189, 0, 161, 137, 118, 3, 157, 188, 4, 156, 149, 118, 3, 157, 188, 4
		defb	159, 4, 161, 137, 4, 164, 188, 4, 163, 149, 4, 189, 2, 161, 137, 118
		defb	3, 157, 152, 4, 156, 188, 118, 3, 157, 149, 4, 159, 152, 4, 161, 188
		defb	4, 164, 149, 4, 163, 188, 4, 189, 0, 161, 135, 118, 3, 157, 188, 4
		defb	156, 147, 118, 3, 157, 188, 4, 159, 4, 161, 135, 4, 164, 188, 4, 163
		defb	147, 4, 189, 2, 161, 135, 118, 3, 159, 149, 4, 161, 188, 118, 3, 163
		defb	147, 4, 164, 147, 118, 3, 166, 159, 4, 164, 147, 118, 3, 163, 159, 118
		defb	3, 0
.mus_s0_p6
		defb	189, 2, 161, 144, 118, 3, 157, 144, 4, 156, 156, 118, 3, 157, 144, 4
		defb	159, 144, 118, 3, 161, 156, 4, 164, 144, 118, 3, 163, 156, 4, 161, 144
		defb	118, 3, 157, 144, 4, 156, 156, 118, 3, 157, 144, 4, 159, 144, 118, 3
		defb	161, 156, 4, 164, 144, 118, 3, 163, 156, 118, 3, 189, 0, 161, 145, 118
		defb	3, 159, 145, 4, 161, 157, 118, 3, 163, 145, 4, 164, 145, 118, 3, 166
		defb	157, 4, 164, 145, 118, 3, 163, 157, 4, 161, 147, 118, 3, 159, 147, 4
		defb	161, 159, 118, 3, 163, 147, 4, 164, 147, 118, 3, 166, 159, 4, 164, 147
		defb	118, 3, 166, 159, 118, 3, 0
.mus_s0_p7
		defb	189, 4, 168, 149, 118, 3, 190, 149, 4, 190, 161, 118, 3, 190, 149, 4
		defb	190, 149, 118, 3, 190, 161, 4, 166, 149, 118, 3, 168, 161, 4, 169, 149
		defb	118, 3, 190, 149, 4, 190, 161, 118, 3, 168, 149, 4, 190, 149, 118, 3
		defb	190, 161, 4, 166, 149, 118, 3, 190, 161, 118, 3, 168, 147, 118, 3, 190
		defb	147, 4, 190, 159, 118, 3, 190, 147, 4, 190, 147, 118, 3, 190, 159, 4
		defb	190, 147, 118, 3, 190, 159, 4, 190, 147, 118, 3, 190, 147, 4, 190, 159
		defb	118, 3, 190, 147, 4, 190, 147, 118, 3, 190, 159, 4, 166, 147, 118, 3
		defb	168, 159, 118, 3, 0
.mus_s0_p8
		defb	189, 4, 169, 144, 118, 3, 190, 144, 4, 190, 156, 118, 3, 190, 144, 4
		defb	168, 144, 118, 3, 190, 156, 4, 190, 144, 118, 3, 190, 156, 4, 171, 144
		defb	118, 3, 190, 144, 4, 169, 156, 118, 3, 190, 144, 4, 190, 144, 118, 3
		defb	190, 156, 4, 169, 144, 118, 3, 171, 156, 118, 3, 173, 145, 118, 3, 190
		defb	145, 4, 190, 157, 118, 3, 190, 145, 4, 190, 145, 118, 3, 190, 157, 4
		defb	190, 145, 118, 3, 190, 157, 4, 189, 2, 157, 145, 118, 3, 157, 145, 4
		defb	169, 157, 118, 3, 157, 145, 4, 157, 145, 118, 3, 169, 157, 4, 157, 145
		defb	118, 3, 169, 157, 118, 3, 0
.mus_s0_p9
		defb	189, 4, 169, 144, 118, 3, 190, 144, 4, 190, 156, 118, 3, 190, 144, 4
		defb	168, 144, 118, 3, 190, 156, 4, 190, 144, 118, 3, 190, 156, 4, 171, 144
		defb	118, 3, 190, 144, 4, 169, 156, 118, 3, 190, 144, 4, 190, 144, 118, 3
		defb	190, 156, 4, 169, 144, 118, 3, 171, 156, 118, 3, 173, 145, 118, 3, 190
		defb	145, 4, 190, 157, 118, 3, 190, 145, 4, 190, 145, 118, 3, 190, 157, 4
		defb	190, 145, 118, 3, 190, 157, 4, 189, 4, 161, 147, 118, 3, 157, 147, 4
		defb	156, 159, 118, 3, 157, 147, 4, 159, 147, 118, 3, 161, 159, 4, 164, 147
		defb	118, 3, 166, 159, 118, 3, 0
.mus_s0_p10
		defb	189, 4, 161, 144, 118, 3, 166, 144, 4, 168, 156, 118, 3, 161, 144, 4
		defb	166, 144, 118, 3, 168, 156, 4, 166, 144, 118, 3, 168, 156, 4, 161, 144
		defb	118, 3, 166, 144, 4, 168, 156, 118, 3, 161, 144, 4, 166, 144, 118, 3
		defb	168, 156, 4, 166, 144, 118, 3, 168, 156, 118, 3, 161, 145, 118, 3, 166
		defb	145, 4, 168, 157, 118, 3, 161, 145, 4, 166, 145, 118, 3, 168, 157, 4
		defb	166, 145, 118, 3, 168, 157, 4, 161, 145, 118, 3, 166, 145, 4, 168, 157
		defb	118, 3, 161, 145, 4, 166, 145, 118, 3, 168, 157, 4, 169, 145, 118, 3
		defb	168, 157, 118, 3, 0
.mus_s0_p11
		defb	189, 4, 161, 147, 118, 3, 166, 147, 4, 168, 159, 118, 3, 161, 147, 4
		defb	166, 147, 118, 3, 168, 159, 4, 166, 147, 118, 3, 168, 159, 4, 161, 147
		defb	118, 3, 166, 147, 4, 168, 159, 118, 3, 161, 147, 4, 166, 147, 118, 3
		defb	168, 159, 4, 166, 147, 118, 3, 168, 159, 118, 3, 189, 2, 161, 149, 118
		defb	3, 166, 149, 4, 168, 161, 4, 161, 149, 4, 166, 149, 4, 168, 161, 4
		defb	166, 149, 4, 168, 161, 4, 161, 152, 4, 166, 152, 4, 168, 164, 4, 161
		defb	154, 4, 166, 154, 122, 3, 168, 166, 121, 3, 169, 156, 122, 3, 171, 169
		defb	123, 3, 0

	; 1: 02 - Dedalo - Menu_00.bbsong - Abbys of Dedalo - Menu (David Sanchez)
.mus_song_1
		defb	4, 16		; Loop start, song length (* 2)
		defw	12			; Size of the instrument table
		defb	0
		defw	20
		defb	0			; Instrument 0
		defb	1
		defw	5
		defb	1			; Instrument 1
		defb	0
		defw	5
		defb	1			; Instrument 2
		defw	mus_s1_p0, mus_s1_p1, mus_s1_p2, mus_s1_p3, mus_s1_p4, mus_s1_p5, mus_s1_p6, mus_s1_p7
.mus_s1_p0
		defb	189, 4, 144, 137, 118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12
		defb	144, 137, 118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12, 144, 137
		defb	118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12, 144, 137, 118, 2
		defb	188, 188, 3, 144, 137, 118, 5, 188, 188, 6, 145, 138, 118, 5, 0
.mus_s1_p1
		defb	189, 4, 144, 137, 118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12
		defb	144, 137, 118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12, 144, 137
		defb	118, 2, 188, 188, 3, 144, 137, 118, 5, 188, 188, 12, 144, 137, 118, 2
		defb	188, 188, 3, 144, 137, 118, 5, 188, 188, 6, 148, 141, 118, 5, 0
.mus_s1_p2
		defb	189, 4, 156, 149, 118, 2, 188, 188, 3, 156, 149, 118, 5, 188, 188, 121
		defb	2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 156, 149, 118, 2, 188, 188
		defb	122, 2, 156, 149, 118, 5, 188, 188, 121, 2, 190, 122, 2, 190, 123, 2
		defb	190, 122, 2, 156, 149, 118, 2, 188, 188, 122, 2, 156, 149, 118, 5, 188
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 156, 149, 118, 2
		defb	188, 188, 122, 2, 156, 149, 118, 2, 190, 122, 2, 188, 188, 121, 2, 190
		defb	122, 2, 157, 150, 123, 2, 190, 122, 2, 0
.mus_s1_p3
		defb	189, 4, 156, 149, 118, 2, 188, 188, 3, 156, 149, 118, 5, 188, 188, 121
		defb	2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 156, 149, 118, 2, 188, 188
		defb	122, 2, 156, 149, 118, 5, 188, 188, 121, 2, 190, 122, 2, 190, 123, 2
		defb	190, 122, 2, 156, 149, 118, 2, 188, 188, 122, 2, 156, 149, 118, 5, 188
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 156, 149, 118, 2
		defb	188, 188, 122, 2, 156, 149, 118, 2, 190, 122, 2, 188, 188, 121, 2, 190
		defb	122, 2, 160, 153, 123, 2, 190, 122, 2, 0
.mus_s1_p4
		defb	189, 4, 161, 149, 118, 2, 190, 188, 3, 190, 149, 118, 5, 190, 188, 121
		defb	2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 157, 149, 118, 2, 190, 188
		defb	122, 2, 190, 149, 118, 5, 190, 188, 121, 2, 190, 122, 2, 157, 123, 2
		defb	190, 122, 2, 162, 149, 118, 2, 190, 188, 122, 2, 190, 149, 118, 5, 190
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 190, 149, 118, 2
		defb	190, 188, 122, 2, 190, 149, 118, 2, 190, 122, 2, 160, 188, 121, 2, 190
		defb	122, 2, 190, 150, 123, 2, 190, 122, 2, 0
.mus_s1_p5
		defb	189, 0, 161, 149, 118, 2, 190, 188, 3, 190, 149, 118, 5, 190, 188, 121
		defb	2, 190, 122, 2, 159, 123, 2, 161, 122, 2, 164, 149, 118, 2, 190, 188
		defb	122, 2, 190, 149, 118, 5, 190, 188, 121, 2, 190, 122, 2, 164, 123, 2
		defb	161, 122, 2, 162, 149, 118, 2, 190, 188, 122, 2, 190, 149, 118, 5, 190
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 159, 149, 118, 2
		defb	190, 188, 122, 2, 190, 149, 118, 2, 190, 122, 2, 162, 188, 121, 2, 190
		defb	122, 2, 190, 153, 123, 2, 190, 122, 2, 0
.mus_s1_p6
		defb	189, 0, 173, 149, 118, 2, 190, 188, 3, 190, 149, 118, 5, 190, 188, 121
		defb	2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 169, 149, 118, 2, 190, 188
		defb	122, 2, 190, 149, 118, 5, 190, 188, 121, 2, 190, 122, 2, 169, 123, 2
		defb	190, 122, 2, 174, 149, 118, 2, 190, 188, 122, 2, 190, 149, 118, 5, 190
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 190, 149, 118, 2
		defb	190, 188, 122, 2, 190, 149, 118, 2, 190, 122, 2, 172, 188, 121, 2, 190
		defb	122, 2, 190, 150, 123, 2, 190, 122, 2, 0
.mus_s1_p7
		defb	189, 0, 173, 149, 118, 2, 190, 188, 3, 190, 149, 118, 5, 190, 188, 121
		defb	2, 190, 122, 2, 171, 123, 2, 173, 122, 2, 176, 149, 118, 2, 190, 188
		defb	122, 2, 190, 149, 118, 5, 190, 188, 121, 2, 190, 122, 2, 176, 123, 2
		defb	173, 122, 2, 174, 149, 118, 2, 190, 188, 122, 2, 190, 149, 118, 5, 190
		defb	188, 121, 2, 190, 122, 2, 190, 123, 2, 190, 122, 2, 189, 2, 171, 149
		defb	118, 2, 190, 188, 122, 2, 190, 149, 118, 2, 190, 122, 2, 174, 188, 121
		defb	2, 190, 122, 2, 190, 153, 123, 2, 190, 122, 2, 0
#endasm
