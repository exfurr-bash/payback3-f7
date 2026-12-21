"""Select the language of the command-line tools without changing game preferences."""
import os


def tr(english, portuguese):
    language = os.environ.get('PB3_LANG', 'en').lower().replace('_', '-')
    return portuguese if language in ('pt', 'pt-br') else english
