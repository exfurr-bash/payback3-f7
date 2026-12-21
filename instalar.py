"""Portuguese entry point retained for existing installation commands."""
import os
os.environ.setdefault('PB3_LANG', 'pt-BR')
from install import main

if __name__ == '__main__':
    main()
