import os
from pathlib import Path
print("cwd:      ", os.getcwd())
print("__file__:", __file__)
print("folder:  ", Path(__file__).resolve().parent)
