from pyfiglet import Figlet
from random import choice
import sys
fontes = None
if len(sys.argv) > 1:
    if sys.argv[1] in ['-f', '--font']:
        if len(sys.argv) > 2:
            figlet = Figlet()
            possible_fonts = figlet.getFonts()
            if sys.argv[2] in possible_fonts:
                fontes = sys.argv[2]
            else:
                sys.exit(1)
        else:
            sys.exit(1)
    else:
        sys.exit(1)
else:
    fontes = Figlet()
    fontes = fontes.getFonts()
    fontes = choice(fontes)
inp = input('input: ')
f = Figlet(font=fontes)
print (f.renderText(inp))
