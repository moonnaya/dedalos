# title_song.py - Saca la cancion 0 (la del titulo) de sound/music.h a un
# bloque aparte, mus/title_song.asm, ensamblado en TITLE_SONG_ADDR y cargado
# por su cuenta desde la cinta. Suena nada mas cargar, antes de inicializar
# nada, y ahi (F800-FFFF) luego van las tablas de rotacion de splib2: no
# ocupa sitio en el binario del juego.
#
# Uso: python title_song.py sound\music.h ..\mus\title_song.asm
#      (despues de convertir las canciones con bbsong2h; si music.h ya esta
#      separado, no hace nada)
import re, sys

TITLE_SONG_ADDR = 0xF800

h, asm = sys.argv[1], sys.argv[2]
s = open(h, encoding='latin-1', newline='').read()
if '.mus_song_0' not in s:
    sys.exit(0)                      # ya separado
nl = '\r\n' if '\r\n' in s else '\n'
a = s.index('.mus_song_0')
a = s.rindex(nl, 0, s.rindex('; 0:', 0, a)) + len(nl)   # desde el comentario "; 0: ..."
b = s.index('.mus_song_1')
b = s.rindex(nl, 0, s.rindex('; 1:', 0, b)) + len(nl)
song = s[a:b]
# pasmo: etiquetas "nombre:" en la columna 0
body = re.sub(r'^\.(mus_\w+)', r'\1:', song, flags=re.M)
out = ('; title_song.asm - La cancion del titulo, sacada de sound/music.h por' + nl +
       '; utils/title_song.py. No editar: convierte las canciones otra vez.' + nl + nl +
       '\torg\t$%04X' + nl + nl) % TITLE_SONG_ADDR + body
open(asm, 'w', encoding='latin-1', newline='').write(out)
s = s[:a] + '\t; 0: la cancion del titulo, aparte (utils/title_song.py): en $%04X' % TITLE_SONG_ADDR + nl + nl + s[b:]
s = s.replace('defw\tmus_song_0', 'defw\t$%04X' % TITLE_SONG_ADDR)
open(h, 'w', encoding='latin-1', newline='').write(s)
print('cancion del titulo separada: %s, en $%04X' % (asm, TITLE_SONG_ADDR))
