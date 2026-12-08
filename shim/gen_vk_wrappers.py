#!/usr/bin/env python3
"""Genera vk_wrappers.inc: una función exportada por cada nombre de vk_needed.txt.

Cada wrapper tiene la firma exacta del vulkan_core.h del NDK y reenvía la llamada al driver
(vk_icdGetInstanceProcAddr / vkGetDeviceProcAddr de la biblioteca cargada en vkshim.c).

uso: gen_vk_wrappers.py <vulkan_core.h> <vk_needed.txt> <salida.inc>
"""
import re
import sys

SKIP = {"vkGetInstanceProcAddr", "vkGetDeviceProcAddr"}  # las escribe vkshim.c a mano
HOOKS = {  # tras la llamada real: guardar el handle para resolver funciones de instancia/dispositivo
    "vkCreateInstance": "if (r == VK_SUCCESS && pInstance) vkshim_on_instance(*pInstance);",
    "vkCreateDevice": "if (r == VK_SUCCESS && pDevice) vkshim_on_device(*pDevice);",
}
DISPATCH_INSTANCE = {"VkInstance", "VkPhysicalDevice"}  # resolver con vkGetInstanceProcAddr(g_instance, …)
DISPATCH_DEVICE = {"VkDevice", "VkQueue", "VkCommandBuffer"}  # resolver con vkGetDeviceProcAddr(g_device, …)


def parse_protos(header_text):
    pat = re.compile(r"VKAPI_ATTR\s+([^;{}()]+?)\s+VKAPI_CALL\s+(vk\w+)\s*\(([^;]*?)\)\s*;", re.S)
    protos = {}
    for m in pat.finditer(header_text):
        ret = " ".join(m.group(1).split())
        name = m.group(2)
        args = " ".join(m.group(3).split())
        protos.setdefault(name, (ret, args))
    return protos


def split_args(args):
    if args in ("", "void"):
        return []
    return [a.strip() for a in args.split(",")]


def arg_name(decl):
    m = re.search(r"(\w+)\s*((\[[^\]]*\]\s*)*)$", decl)
    if not m:
        raise ValueError("no pude leer el nombre del parámetro: " + decl)
    return m.group(1)


def first_type(decl):
    m = re.match(r"(?:const\s+)?(\w+)", decl)
    return m.group(1) if m else ""


def emit(name, ret, args_text):
    args = split_args(args_text)
    names = [arg_name(a) for a in args]
    sig = ", ".join(args) if args else "void"
    call = ", ".join(names)
    t = first_type(args[0]) if args else ""
    kind = 1 if t in DISPATCH_INSTANCE else 2 if t in DISPATCH_DEVICE else 0
    hook = HOOKS.get(name)
    out = []
    out.append(f"typedef {ret} (*wrap_{name}_fn)({sig});")
    out.append(f"VKAPI_ATTR {ret} VKAPI_CALL {name}({sig}) {{")
    out.append(f"    static wrap_{name}_fn fp;")
    out.append(f"    if (!fp) fp = (wrap_{name}_fn)vkshim_resolve({kind}, \"{name}\");")
    if ret == "void":
        out.append("    if (!fp) return;")
        out.append(f"    fp({call});")
    else:
        fail = "VK_ERROR_INITIALIZATION_FAILED" if ret == "VkResult" else f"({ret})0"
        out.append(f"    if (!fp) return {fail};")
        if hook:
            out.append(f"    {ret} r = fp({call});")
            out.append(f"    {hook}")
            out.append("    return r;")
        else:
            out.append(f"    return fp({call});")
    out.append("}")
    return "\n".join(out) + "\n"


def main():
    if len(sys.argv) != 4:
        sys.exit(__doc__)
    header = open(sys.argv[1], encoding="utf-8", errors="replace").read()
    needed = [l.strip() for l in open(sys.argv[2], encoding="utf-8") if l.strip()]
    protos = parse_protos(header)
    missing = [n for n in needed if n not in protos and n not in SKIP]
    if missing:
        sys.exit("ERROR: sin prototipo en el header para: " + ", ".join(missing))
    chunks = ["/* generado por gen_vk_wrappers.py. no edit manual. */\n"]
    count = 0
    for name in needed:
        if name in SKIP:
            continue
        ret, args = protos[name]
        chunks.append(emit(name, ret, args))
        count += 1
    open(sys.argv[3], "w", encoding="utf-8").write("\n".join(chunks))
    print(f"ok: {count} wrapper ditulis ke {sys.argv[3]}")


if __name__ == "__main__":
    main()
