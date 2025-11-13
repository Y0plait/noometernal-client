# NoomEternal-Client

To use with raylib as submodule: 

- if repo already cloned:

```bash
make clean
git pull
git submodule update --init --recursive
make
make run
```

- otherwise:

```bash
git clone <repo_url> --recurse-submodules
make
make run
```