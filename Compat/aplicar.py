"""Run the compatibility tool using the original Portuguese command."""
import os

if __name__ == '__main__':
    os.environ.setdefault('PB3_LANG', 'pt-BR')
    from apply import main
    main()
