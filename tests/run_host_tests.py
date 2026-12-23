"""Run from any directory. Requires a host C compiler, not ESP-IDF."""
import os,pathlib,subprocess,tempfile
root=pathlib.Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_profile"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-pedantic","-I",str(root/"main"),str(root/"tests/test_profile.c"),"-lm","-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)

with tempfile.TemporaryDirectory() as work:
 exe=pathlib.Path(work)/"test_commands"
 subprocess.run([os.environ.get("CC","cc"),"-std=c11","-Wall","-Wextra","-Werror","-I",str(root/"tests/stubs"),"-I",str(root/"main"),str(root/"tests/test_commands.c"),"-o",str(exe)],check=True)
 subprocess.run([str(exe)],check=True)
