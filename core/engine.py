"""EXPERIMENT · coordinación contractual. Python 3.11+.

Adaptación de Engine 21.5.0 de Ilver Villasmil. Se conservan el descubrimiento
universal y la detección de ciclos. El inventario no habilita la ejecución.
Desde cualquier directorio:
  python3 core/engine.py --list
  python3 core/engine.py --diagnostico
  python3 core/engine.py --native
  python3 core/engine.py --web       (diagnóstico de entradas web)
En modo nativo se recibe una solicitud JSON por línea en stdin:
  {"modulo":"auditor","capacidad":"identidad_numero","entrada":"355444"}
  {"modulo":"T_TAC","capacidad":"ttac_scene","entrada":["1","7","7",7,"mult"]}
La matemática y la admisión de trabajo pertenecen a sus implementaciones.
"""
from __future__ import annotations
import argparse
import ctypes as ct
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile
from graphlib import TopologicalSorter
from html.parser import HTMLParser
from typing import Any, Dict, Optional

class StructuralIntegrityError(RuntimeError):
    pass

class ArranqueError(RuntimeError):
    pass

def _ciclos(aristas: dict[str, set[str]]) -> list[list[str]]:
    """Componentes fuertemente conexas (Tarjan, iterativo) con más de un módulo,
    sobre los imports de ámbito de módulo entre módulos del mundo."""
    indice: dict[str, int] = {}
    bajo: dict[str, int] = {}
    pila: list[str] = []
    en_pila: set[str] = set()
    ciclos: list[list[str]] = []
    contador = 0
    for raiz in sorted(aristas):
        if raiz in indice:
            continue
        trabajo = [(raiz, iter(sorted(aristas.get(raiz, ()))))]
        indice[raiz] = bajo[raiz] = contador; contador += 1
        pila.append(raiz); en_pila.add(raiz)
        while trabajo:
            v, it = trabajo[-1]
            avanzado = False
            for w in it:
                if w not in aristas:
                    continue
                if w not in indice:
                    indice[w] = bajo[w] = contador; contador += 1
                    pila.append(w); en_pila.add(w)
                    trabajo.append((w, iter(sorted(aristas.get(w, ())))))
                    avanzado = True
                    break
                if w in en_pila:
                    bajo[v] = min(bajo[v], indice[w])
            if avanzado:
                continue
            trabajo.pop()
            if trabajo:
                bajo[trabajo[-1][0]] = min(bajo[trabajo[-1][0]], bajo[v])
            if bajo[v] == indice[v]:
                comp = []
                while True:
                    w = pila.pop(); en_pila.discard(w); comp.append(w)
                    if w == v:
                        break
                if len(comp) > 1 or v in aristas.get(v, ()):
                    ciclos.append(sorted(comp))
    return ciclos


def descubrir_recursos_universales(
    carpeta: Path,
    *,
    validadores: Optional[Dict[str, Any]] = None,
) -> Dict[str, Dict[str, Any]]:

    """
    Descubre e interpreta recursos según su contexto.

    Cada recurso conserva su naturaleza tecnológica,
    su representación y su mecanismo de validación.

    Ningún formato se excluye del descubrimiento.
    Ningún formato desconocido se considera inválido
    únicamente por ser desconocido.

    La autorización corresponde exclusivamente al Engine.
    """

    import os
    import ast
    import io
    import stat
    import json
    import hashlib
    import tokenize
    import tomllib
    import mimetypes

    raiz = Path(carpeta).resolve(strict=True)

    if not raiz.is_dir():
        raise StructuralIntegrityError(
            f"Directorio de recursos inválido: {raiz}"
        )

    registro: Dict[str, Dict[str, Any]] = {}
    validadores = dict(validadores or {})

    # ┏━━━━ 38.1 — CONTEXTUAL KNOWLEDGE ━━━━━━━━━━━━━━━━━┓

    contextos = {
        # Programming languages
        ".py": "python",
        ".pyw": "python",
        ".pyi": "python",
        ".c": "c",
        ".h": "c_header",
        ".cpp": "cpp",
        ".cc": "cpp",
        ".cxx": "cpp",
        ".hpp": "cpp_header",
        ".hxx": "cpp_header",
        ".rs": "rust",
        ".go": "go",
        ".zig": "zig",
        ".java": "java",
        ".kt": "kotlin",
        ".kts": "kotlin",
        ".cs": "csharp",
        ".fs": "fsharp",
        ".js": "javascript",
        ".mjs": "javascript",
        ".cjs": "javascript",
        ".ts": "typescript",
        ".tsx": "typescript_jsx",
        ".jsx": "javascript_jsx",
        ".php": "php",
        ".rb": "ruby",
        ".lua": "lua",
        ".pl": "perl",
        ".swift": "swift",
        ".dart": "dart",
        ".r": "r",
        ".jl": "julia",
        ".f90": "fortran",
        ".f95": "fortran",
        ".adb": "ada",
        ".ads": "ada",
        ".hs": "haskell",
        ".ml": "ocaml",
        ".ex": "elixir",
        ".exs": "elixir",
        ".erl": "erlang",
        ".lisp": "lisp",
        ".clj": "clojure",
        ".scala": "scala",
        ".sol": "solidity",
        ".asm": "assembly",
        ".s": "assembly",
        ".ll": "llvm_ir",

        # Execution and automation
        ".sh": "shell",
        ".bash": "bash",
        ".zsh": "zsh",
        ".ps1": "powershell",
        ".bat": "batch",
        ".cmd": "batch",

        # Computational acceleration
        ".cu": "cuda",
        ".cuh": "cuda_header",
        ".cl": "opencl",
        ".metal": "metal",
        ".spv": "spirv",

        # Hardware description
        ".v": "verilog",
        ".sv": "systemverilog",
        ".vhd": "vhdl",
        ".vhdl": "vhdl",

        # Structured data
        ".json": "json",
        ".jsonl": "json_lines",
        ".xml": "xml",
        ".yaml": "yaml",
        ".yml": "yaml",
        ".toml": "toml",
        ".csv": "csv",
        ".tsv": "tsv",
        ".ini": "ini",
        ".cbor": "cbor",
        ".proto": "protobuf_schema",
        ".msgpack": "messagepack",

        # Documentation and presentation
        ".md": "markdown",
        ".markdown": "markdown",
        ".rst": "restructuredtext",
        ".txt": "text",
        ".log": "log",
        ".html": "html",
        ".htm": "html",
        ".css": "css",
        ".tex": "latex",
        ".pdf": "pdf",

        # Cryptographic resources
        ".pem": "pem",
        ".der": "der",
        ".crt": "certificate",
        ".cer": "certificate",
        ".sig": "signature",
        ".key": "key_material",
        ".sha256": "sha256_manifest",

        # Binary and compiled resources
        ".pyc": "python_bytecode",
        ".pyd": "native_library",
        ".so": "native_library",
        ".dll": "native_library",
        ".dylib": "native_library",
        ".a": "static_library",
        ".lib": "static_library",
        ".o": "object_file",
        ".obj": "object_file",
        ".exe": "executable",
        ".wasm": "webassembly",
        ".class": "java_bytecode",
        ".bin": "binary",
        ".dat": "data",

        # Storage and computational models
        ".sql": "sql",
        ".db": "database",
        ".sqlite": "sqlite",
        ".sqlite3": "sqlite",
        ".onnx": "onnx",
        ".safetensors": "safetensors",

        # Containers and compressed resources
        ".zip": "zip",
        ".tar": "tar",
        ".gz": "gzip",
        ".xz": "xz",
        ".7z": "7zip",
        ".jar": "java_archive",
    }

    # This mapping provides contextual knowledge.
    # It does not restrict universal discovery.

    # ┏━━━━ 38.2 — CONTEXTUAL IDENTIFICATION ━━━━━━━━━━━━┓

    def identificar_contexto(recurso, cabecera):

        nombre = recurso.name.lower()
        extension = recurso.suffix.lower()

        contexto_declarado = contextos.get(
            extension,
            "desconocido",
        )

        contexto_detectado = "desconocido"

        firmas = (
            (b"\x7fELF", "elf"),
            (b"MZ", "mz"),
            (b"\x00asm", "webassembly"),
            (b"%PDF-", "pdf"),
            (b"SQLite format 3\x00", "sqlite"),
            (b"PK\x03\x04", "zip"),
            (b"PK\x05\x06", "zip"),
            (b"\x1f\x8b", "gzip"),
            (b"\xfd7zXZ\x00", "xz"),
            (b"7z\xbc\xaf\x27\x1c", "7zip"),
        )

        for firma, contexto in firmas:
            if cabecera.startswith(firma):
                contexto_detectado = contexto
                break

        # Context determined by conventional resource name.

        if nombre.startswith("sha256sums"):
            contexto_declarado = "sha256_manifest"

        elif (
            nombre == "makefile"
            or nombre.startswith("makefile.")
            or nombre.endswith(".mk")
        ):
            contexto_declarado = "makefile"

        elif nombre == "dockerfile":
            contexto_declarado = "dockerfile"

        elif nombre in {
            "readme",
            "license",
            "licence",
            "notice",
            "authors",
            "changelog",
        }:
            contexto_declarado = "documentation"

        # Context determined by interpreter declaration.

        if cabecera.startswith(b"#!"):

            primera = cabecera.splitlines()[0].lower()

            interpretes = (
                (b"python", "python"),
                (b"bash", "bash"),
                (b"zsh", "zsh"),
                (b"node", "javascript"),
                (b"ruby", "ruby"),
                (b"perl", "perl"),
                (b"lua", "lua"),
            )

            for indicador, contexto in interpretes:
                if indicador in primera:
                    contexto_detectado = contexto
                    break

        # Determine the physical representation.

        if not cabecera:
            representacion = "vacio"

        elif cabecera.startswith(
            (b"\xff\xfe", b"\xfe\xff")
        ):
            representacion = "texto_utf16_probable"

        elif b"\x00" in cabecera:
            representacion = "binario"

        else:
            try:
                import codecs

                decodificador = codecs.getincrementaldecoder(
                    "utf-8"
                )()

                decodificador.decode(
                    cabecera,
                    final=False,
                )

                representacion = "texto"

            except UnicodeDecodeError:
                representacion = "desconocida"

        # Preserve declared context unless stronger
        # evidence is required for an unknown resource.

        contexto = contexto_declarado

        if contexto == "desconocido":
            contexto = contexto_detectado

        if contexto == "desconocido":
            contexto = representacion

        return {
            "contexto": contexto,
            "contexto_declarado": contexto_declarado,
            "contexto_detectado": contexto_detectado,
            "representacion": representacion,
        }

    # ┏━━━━ 38.3 — CONTEXTUAL INTERPRETATION ━━━━━━━━━━━━━┓

    def interpretar_contexto(contenido, contexto):

        resultado = {
            "estado": "NO_VERIFICABLE",
            "alcance": "identificacion",
            "error": None,
            "declaraciones": [],
        }

        try:

            # Python belongs exclusively to Python.

            if contexto == "python":

                codificacion, _ = tokenize.detect_encoding(
                    io.BytesIO(contenido).readline
                )

                texto = contenido.decode(codificacion)
                arbol_ast = ast.parse(texto)

                resultado["declaraciones"] = sorted({
                    nodo.name
                    for nodo in arbol_ast.body
                    if isinstance(
                        nodo,
                        (
                            ast.FunctionDef,
                            ast.AsyncFunctionDef,
                            ast.ClassDef,
                        ),
                    )
                })

                resultado["estado"] = "VALIDADO"
                resultado["alcance"] = "sintaxis_python"

            # JSON belongs exclusively to JSON.

            elif contexto == "json":

                def pares_unicos(pares):

                    objeto = {}

                    for clave, valor in pares:
                        if clave in objeto:
                            raise ValueError(
                                f"Clave JSON duplicada: {clave}"
                            )

                        objeto[clave] = valor

                    return objeto

                def constante_invalida(valor):
                    raise ValueError(
                        f"Constante JSON inválida: {valor}"
                    )

                json.loads(
                    contenido,
                    object_pairs_hook=pares_unicos,
                    parse_constant=constante_invalida,
                )

                resultado["estado"] = "VALIDADO"
                resultado["alcance"] = "sintaxis_json"

            # TOML belongs exclusively to TOML.

            elif contexto == "toml":

                tomllib.loads(
                    contenido.decode("utf-8")
                )

                resultado["estado"] = "VALIDADO"
                resultado["alcance"] = "sintaxis_toml"

            # Markdown is documentation, not Python.

            elif contexto in {
                "markdown",
                "documentation",
                "text",
                "log",
                "restructuredtext",
            }:

                if contenido.startswith(
                    (b"\xff\xfe", b"\xfe\xff")
                ):
                    texto = contenido.decode("utf-16")

                else:
                    texto = contenido.decode("utf-8-sig")

                if "\x00" in texto:
                    raise ValueError(
                        "Caracteres NUL en recurso textual"
                    )

                resultado["estado"] = "PARCIAL"
                resultado["alcance"] = (
                    "codificacion_y_estructura_textual"
                )

            # SHA256 manifests have their own structure.

            elif contexto == "sha256_manifest":

                import re

                texto = contenido.decode("utf-8")

                entradas = [
                    linea.strip()
                    for linea in texto.splitlines()
                    if linea.strip()
                    and not linea.lstrip().startswith("#")
                ]

                if not entradas:
                    raise ValueError(
                        "Manifiesto SHA256 vacío"
                    )

                for linea in entradas:

                    if not re.fullmatch(
                        r"[a-fA-F0-9]{64}\s+.+",
                        linea,
                    ):
                        raise ValueError(
                            "Entrada SHA256 inválida"
                        )

                resultado["estado"] = "PARCIAL"
                resultado["alcance"] = (
                    "estructura_manifiesto_sha256"
                )

            # Native languages, binary formats and future
            # representations require their own validators.

            else:

                resultado["estado"] = "NO_VERIFICABLE"
                resultado["alcance"] = (
                    "validador_especializado_requerido"
                )

        except Exception as error:

            resultado["estado"] = "RECHAZADO"
            resultado["error"] = (
                f"{type(error).__name__}: {error}"
            )

        return resultado

    # ┏━━━━ 38.4 — UNIVERSAL DISCOVERY ━━━━━━━━━━━━━━━━━━┓

    def error_recorrido(error):

        raise StructuralIntegrityError(
            f"Descubrimiento incompleto: {error}"
        )

    for directorio, subdirectorios, archivos in os.walk(
        raiz,
        topdown=True,
        followlinks=False,
        onerror=error_recorrido,
    ):

        subdirectorios[:] = sorted(n for n in subdirectorios if n not in {".git", "__pycache__"})
        archivos.sort()

        base = Path(directorio)

        for nombre in subdirectorios:

            if (base / nombre).is_symlink():

                raise StructuralIntegrityError(
                    f"Directorio simbólico no autorizado: "
                    f"{base / nombre}"
                )

        for nombre in archivos:

            recurso = base / nombre
            ruta = recurso.relative_to(raiz).as_posix()

            # ┏━━━━ 38.5 — PHYSICAL CONTAINMENT ━━━━━━━━━┓

            estado = recurso.lstat()

            if not stat.S_ISREG(estado.st_mode):

                raise StructuralIntegrityError(
                    f"Recurso no regular: {ruta}"
                )

            fisico = recurso.resolve(strict=True)

            if not fisico.is_relative_to(raiz):

                raise StructuralIntegrityError(
                    f"Recurso fuera del módulo: {ruta}"
                )

            # ┏━━━━ 38.6 — CRYPTOGRAPHIC FINGERPRINT ━━━━━┓

            huella = hashlib.sha256()
            bloques = []

            with fisico.open("rb") as flujo:

                inicial = os.fstat(flujo.fileno())

                if (
                    inicial.st_dev != estado.st_dev
                    or inicial.st_ino != estado.st_ino
                ):

                    raise StructuralIntegrityError(
                        f"Identidad física alterada: {ruta}"
                    )

                while bloque := flujo.read(1024 * 1024):

                    huella.update(bloque)
                    bloques.append(bloque)

                final = os.fstat(flujo.fileno())

            if (
                inicial.st_size != final.st_size
                or inicial.st_mtime_ns != final.st_mtime_ns
                or inicial.st_ctime_ns != final.st_ctime_ns
            ):

                raise StructuralIntegrityError(
                    f"Recurso modificado durante lectura: "
                    f"{ruta}"
                )

            contenido = b"".join(bloques)
            cabecera = contenido[:8192]

            # ┏━━━━ 38.7 — CONTEXT RESOLUTION ━━━━━━━━━━━┓

            identidad = identificar_contexto(
                recurso,
                cabecera,
            )

            contexto = identidad["contexto"]

            interpretacion = interpretar_contexto(
                contenido,
                contexto,
            )

            mime, codificacion = mimetypes.guess_type(
                recurso.name,
                strict=False,
            )

            # ┏━━━━ 38.8 — CONTEXTUAL RESOURCE RECORD ━━━━┓

            registro[ruta] = {
                "ruta": ruta,
                "nombre": recurso.name,
                "extension": recurso.suffix.lower(),

                "contexto": contexto,

                "contexto_declarado":
                    identidad["contexto_declarado"],

                "contexto_detectado":
                    identidad["contexto_detectado"],

                "representacion":
                    identidad["representacion"],

                "mime_estimado": mime,
                "codificacion_estimada": codificacion,

                "tamano": final.st_size,
                "sha256": huella.hexdigest(),

                "existencia": True,
                "integridad_calculada": True,

                "interpretacion": interpretacion,

                "validacion":
                    interpretacion["estado"],

                "alcance_validacion":
                    interpretacion["alcance"],

                "error":
                    interpretacion["error"],

                "autorizado": False,
            }

            # ┏━━━━ 38.9 — EXTENSIBLE CONTEXT VALIDATION ━┓

            validador = validadores.get(contexto)

            if validador is not None:

                if not callable(validador):

                    raise StructuralIntegrityError(
                        f"Validador inválido: {contexto}"
                    )

                if (
                    registro[ruta]["validacion"]
                    != "RECHAZADO"
                ):

                    try:

                        resultado = validador(
                            contenido,
                            dict(registro[ruta]),
                        )

                        if resultado is True:

                            registro[ruta]["validacion"] = (
                                "VALIDADO"
                            )

                            registro[ruta][
                                "alcance_validacion"
                            ] = "validador_contextual"

                        else:

                            registro[ruta]["validacion"] = (
                                "RECHAZADO"
                            )

                            registro[ruta]["error"] = (
                                "Validador contextual rechazó "
                                "el recurso"
                            )

                    except Exception as error:

                        registro[ruta]["validacion"] = (
                            "RECHAZADO"
                        )

                        registro[ruta]["error"] = (
                            f"{type(error).__name__}: {error}"
                        )

            # Authorization remains exclusively
            # with the Engine.

    # ┏━━━━ 38.10 — DETERMINISTIC INVENTORY ━━━━━━━━━━━━━━┓

    return dict(sorted(registro.items()))


class Scripts(HTMLParser):
    def __init__(self):
        super().__init__()
        self.locales = []

    def handle_starttag(self, tag, attrs):
        src = dict(attrs).get('src')
        if tag == 'script' and src and not src.startswith(('https://','http://','//')):
            self.locales.append(src.split('?')[0].split('#')[0].removeprefix('./'))


class Engine:
    def __init__(self, raiz=None):
        self.raiz = Path(raiz).resolve() if raiz else Path(__file__).resolve().parents[1]
        self.estado = 'NO_INICIADO'
        self._tmp = None
        self._activos = {}
        self.traza = []
        self.recursos = descubrir_recursos_universales(self.raiz)
        self.errores_arranque = [f"{p} · {r['error']}" for p,r in self.recursos.items()
                                 if r['validacion']=='RECHAZADO']
        self.registro = {'core': []}
        for ruta in self.recursos:
            partes = ruta.split('/')
            if partes[0]=='core':
                self.registro['core'].append(ruta)
            elif partes[0]=='modules' and len(partes)>=3:
                if partes[1]=='core':
                    raise StructuralIntegrityError('Nombre reservado duplicado: core')
                self.registro.setdefault(partes[1],[]).append(ruta)
        self.grafo = {nombre:set() for nombre in self.registro}
        self.capacidades = {nombre:[] for nombre in self.registro}
        self.certificados = [p for p in self.registro.get('certificates',[]) if p.endswith('.json')]
        self.fuentes = {}
        self._contratos()

    def _leer(self, ruta):
        return (self.raiz/ruta).read_text(encoding='utf-8') if ruta in self.recursos else ''

    def _contratos(self):
        # Los tres __init__.py del proyecto no declaran capacidades ejecutables.
        # Se reconocen los dos contratos C existentes, nunca se importa código por extensión.
        for nombre, rutas in self.registro.items():
            if nombre=='core':
                continue
            cpp = [p for p in rutas if p.endswith('.cpp')]
            self.fuentes[nombre] = cpp
            if nombre not in ('auditor','T_TAC') and (cpp or any(
                    p.endswith(('.rs','.c','.cc','.so','.dll','.wasm','.js','.mjs'))
                    or (p.endswith('.py') and self._leer(p).strip()) for p in rutas)):
                self.errores_arranque.append(f'{nombre} · requiere contrato de ejecución')
        for nombre, funcion in [('auditor','auditor_call'),('T_TAC','ttac_scene')]:
            textos = [self._leer(p) for p in self.fuentes.get(nombre,[])]
            propietarios = [t for t in textos if re.search(
                r'extern\s+"C"\s+const\s+char\s*\*\s*'+funcion+r'\s*\(',t)]
            if len(propietarios)!=1:
                self.errores_arranque.append(f'{nombre} · se esperaba un propietario de {funcion}')
                continue
            if nombre=='auditor':
                self.grafo[nombre].add('core')
                self.capacidades[nombre]=sorted(set(re.findall(
                    r'\bmethod\s*==\s*"([A-Za-z_0-9]+)"',propietarios[0])))
                if not self.capacidades[nombre]:
                    self.errores_arranque.append('Auditor sin rutas reconocibles')
            else:
                self.capacidades[nombre]=[funcion]
        self.administradores = [p for p in self.registro['core'] if p.endswith('.rs')
            and re.search(r'\bfn\s+cap_dinamica_determinada\s*\(',self._leer(p))]
        if len(self.administradores)!=1:
            self.errores_arranque.append('No se identificó un administrador Rust único')
        for ruta in self.registro['core']:
            if ruta.endswith('.rs'):
                self.capacidades['core'].extend(re.findall(
                    r'(?m)^pub\s+fn\s+(\w+)',self._leer(ruta)))
        self.capacidades['core']=sorted(set(self.capacidades['core']))
        if self.certificados:
            self.grafo['certificates'].add('auditor')
        for ciclo in _ciclos(self.grafo):
            self.errores_arranque.append('Ciclo: '+', '.join(ciclo))
        self.orden = [] if self.errores_arranque else list(TopologicalSorter(self.grafo).static_order())

    def diagnostico(self, web=False):
        errores = list(self.errores_arranque)
        if not any(re.search(r'\bfn\s+core_pinza_segmento\s*\(',self._leer(p))
                   for p in self.registro['core'] if p.endswith('.rs')):
            errores.append('El auditor pide core_pinza_segmento y CORE no declara esa función')
        for programa in (os.getenv('RUSTC','rustc'), 'em++' if web else os.getenv('CXX','g++')):
            if not shutil.which(programa):
                errores.append(f'Compilador no encontrado en PATH: {programa}')
        if web:
            if not any('engine.py' in self._leer(p) for p in self.recursos
                       if p.startswith('.github/workflows/') and p.endswith(('.yaml','.yml'))):
                errores.append('Los workflows no invocan engine.py')
            if 'index.html' not in self.recursos:
                errores.append('Falta index.html')
            parser = Scripts()
            parser.feed(self._leer('index.html'))
            for ruta in parser.locales:
                if ruta not in self.recursos:
                    errores.append(f'index.html solicita un recurso ausente: {ruta}')
            for p in self.recursos:
                if p.startswith('.github/workflows/') and p.endswith(('.yml','.yaml')):
                    for destino in sorted(set(re.findall(r'\bbash[ \t]+([\w./-]+)',self._leer(p)))):
                        if destino not in self.recursos:
                            errores.append(f'{p} invoca un archivo ausente: {destino}')
        return errores

    def paquete_omega(self):
        return dict(estado=self.estado, recursos=len(self.recursos),
                    modulos={n:len(v) for n,v in self.registro.items()},
                    dependencias={n:sorted(v) for n,v in self.grafo.items()},
                    capacidades_detectadas=self.capacidades, orden=self.orden,
                    certificados_descubiertos=len(self.certificados),
                    errores=self.errores_arranque, traza=self.traza.copy())

    def _compilar(self, carpeta):
        rust = os.getenv('RUSTC','rustc')
        cpp = os.getenv('CXX','g++')
        core = carpeta/'core.a'
        def ejecutar(*cmd):
            subprocess.run(cmd,cwd=self.raiz,check=True)
        ejecutar(rust,'--edition=2021','--crate-type=staticlib','-O',
                 '-C','relocation-model=pic',self.administradores[0],'-o',core)
        self.traza.append('CORE compilado')
        sistema = ['-ldl','-lpthread','-lm']
        if sys.platform=='darwin':
            sistema=['-framework','Security','-framework','CoreFoundation','-liconv']
        if os.name=='nt':
            sistema=['-lws2_32','-luserenv','-lntdll','-lbcrypt','-ladvapi32','-lsynchronization']
        for nombre in self.orden:
            if nombre not in ('auditor','T_TAC'):
                continue
            fuentes = [p for p in self.fuentes[nombre] if Path(p).name!='main.cpp']
            flags = ['-std=c++23','-O2','-fPIC','-dynamiclib' if sys.platform=='darwin' else '-shared']
            if nombre=='auditor':
                flags.append('-DEXPERIMENT_CORE_PINZA')
                fuentes.append(core)
            if sys.platform.startswith('linux'):
                flags.append('-Wl,-z,defs')
            if os.name=='nt':
                flags.append('-Wl,--export-all-symbols')
            lib = carpeta/(nombre+('.dll' if os.name=='nt' else '.so'))
            ejecutar(cpp,*flags,*fuentes,'-lgmpxx','-lgmp',*sistema,'-o',lib)
            self._cargar(nombre,lib)
            self.traza.append(nombre+' enlazado')

    def _cargar(self,nombre,lib):
        modulo=ct.CDLL(str(lib))
        if nombre=='auditor':
            funcion=modulo.auditor_call
            funcion.argtypes=[ct.c_char_p]*2
        elif nombre=='T_TAC':
            funcion=modulo.ttac_scene
            funcion.argtypes=[ct.c_char_p]*3+[ct.c_uint,ct.c_char_p]
        else:
            raise ArranqueError(nombre)
        funcion.restype=ct.c_char_p
        self._activos[nombre]=funcion

    def arrancar(self):
        if self.estado!='NO_INICIADO':
            raise ArranqueError('Se requiere una instancia nueva')
        self.estado='CARGANDO'
        try:
            errores=self.diagnostico()
            if errores:
                raise ArranqueError(' · '.join(errores))
            self._tmp=tempfile.TemporaryDirectory(prefix='experiment-')
            self._compilar(Path(self._tmp.name))
            if set(self._activos)!={'T_TAC','auditor'}:
                raise ArranqueError('Carga incompleta')
            if descubrir_recursos_universales(self.raiz)!=self.recursos:
                raise ArranqueError('El proyecto cambió durante la carga')
            self.estado='OPERATIVO'
        except Exception as exc:
            self.cerrar()
            self.estado='RECHAZADO'
            self.errores_arranque.append(str(exc))
            raise ArranqueError(str(exc)) from exc
        return self

    def ejecutar_capacidad(self,modulo,capacidad,entrada):
        if self.estado!='OPERATIVO':
            raise ArranqueError('Ejecución bloqueada · '+self.estado)
        if modulo not in self._activos or capacidad not in self.capacidades.get(modulo,[]):
            raise ValueError('Capacidad sin propietario registrado')
        def texto(x):
            if not isinstance(x,str) or '\0' in x:
                raise ValueError('Se requiere texto sin NUL')
            return x.encode('utf-8')
        if modulo=='auditor':
            raw=entrada if isinstance(entrada,str) else json.dumps(entrada,allow_nan=False)
            args=(texto(capacidad),texto(raw))
        else:
            l,b,p,g,modo=entrada
            if type(g)!=int or ct.c_uint(g).value!=g:
                raise ValueError('Resolución fuera del tipo unsigned del puente')
            args=(texto(l),texto(b),texto(p),g,texto(modo))
        try:
            resultado=json.loads(self._activos[modulo](*args))
            if not isinstance(resultado,dict):
                raise ArranqueError('Respuesta sin estructura')
            self.traza.append([modulo,capacidad,resultado.get('estado',resultado.get('ok'))])
            return resultado
        except Exception:
            self.cerrar()
            self.estado='RECHAZADO'
            raise

    def verificar_certificado(self,ruta):
        if self.estado!='OPERATIVO':
            raise ArranqueError('Ejecución bloqueada · '+self.estado)
        if ruta not in self.certificados:
            raise ValueError('Recurso ajeno al registro de certificados')
        import hashlib
        archivo=self.raiz/ruta
        if archivo.resolve()!=archivo:
            raise StructuralIntegrityError('Cambió la ruta del certificado')
        contenido=archivo.read_bytes()
        if hashlib.sha256(contenido).hexdigest()!=self.recursos[ruta]['sha256']:
            raise StructuralIntegrityError('Cambió el certificado desde el arranque')
        return self.ejecutar_capacidad('auditor','verificar_json',contenido.decode('utf-8'))

    def cerrar(self):
        self.estado='CERRADO'
        self._activos.clear()
        if self._tmp:
            self._tmp.cleanup()
            self._tmp=None


def main():
    parser=argparse.ArgumentParser(description=__doc__,formatter_class=argparse.RawDescriptionHelpFormatter)
    modos=parser.add_mutually_exclusive_group()
    for opcion in ('list','diagnostico','web','native'):
        modos.add_argument('--'+opcion,action='store_true')
    args=parser.parse_args()
    motor=Engine()
    if args.list:
        for p,info in motor.recursos.items():
            print(info['contexto'],info['validacion'],p)
        return int(bool(motor.errores_arranque))
    if args.diagnostico or args.web:
        reporte=motor.paquete_omega()
        reporte['errores']=motor.diagnostico(args.web)
        reporte['estado']='BLOQUEADO' if reporte['errores'] else 'SIN_INICIAR'
        print(json.dumps(reporte,ensure_ascii=False,indent=2))
        return int(bool(reporte['errores']))
    try:
        motor.arrancar()
        print(json.dumps(motor.paquete_omega(),ensure_ascii=False),flush=True)
        for linea in sys.stdin:
            pedido=json.loads(linea)
            if 'certificado' in pedido:
                resultado=motor.verificar_certificado(pedido['certificado'])
            else:
                resultado=motor.ejecutar_capacidad(pedido['modulo'],pedido['capacidad'],pedido['entrada'])
            print(json.dumps(resultado,ensure_ascii=False),flush=True)
    finally:
        motor.cerrar()
    return 0


if __name__=='__main__':
    try:
        sys.exit(main())
    except (OSError,RuntimeError,ValueError,KeyError,TypeError) as error:
        sys.exit('EXPERIMENT · '+str(error))
