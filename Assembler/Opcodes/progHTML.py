import json
import os
import copy
from bs4 import BeautifulSoup

operand_map = {
    "r8": ["r8"],
    "r16": ["r16"],
    "r32": ["r32"],
    "r16/32": ["r16", "r32"],
    "m8": ["m8"],
    "m16": ["m16"],
    "m32": ["m32"],
    "m16/32": ["m16", "m32"],
    "r/m8": ["r8", "m8"],
    "r/m16": ["r16", "m16"],
    "r/m32": ["r32", "m32"],
    "r/m16/32": ["r16", "r32", "m16", "m32"],
    "imm8": ["imm8"],
    "imm16": ["imm16"],
    "imm32": ["imm32"],
    "imm16/32": ["imm16", "imm32"],
    "rel8": ["rel8"],
    "rel16/32": ["rel16", "rel32"]
}

register__id_map = {
    0: ["AL", "AX", "EAX", "MM0", "XMM0", "YMM0", "ZMM0", "ES", "CR0", "DR0"],
    1: ["CL", "CX", "ECX", "MM1", "XMM1", "YMM1", "ZMM1", "CS", "CR1", "DR1"],
    2: ["DL", "DX", "EDX", "MM2", "XMM2", "YMM2", "ZMM2", "SS", "CR2", "DR2"],
    3: ["BL", "BX", "EBX", "MM3", "XMM3", "YMM3", "ZMM3", "DS", "CR3", "DR3"],
    4: ["AH", "SP", "ESP", "MM4", "XMM4", "YMM4", "ZMM4", "FS", "CR4", "DR4"],
    5: ["CH", "BP", "EBP", "MM5", "XMM5", "YMM5", "ZMM5", "GS", "CR5", "DR5"],
    6: ["DH", "SI", "ESI", "MM6", "XMM6", "YMM6", "ZMM6", "res.", "CR6", "DR6"],
    7: ["BH", "DI", "EDI", "MM7", "XMM7", "YMM7", "ZMM7", "res.", "CR7", "DR7"]
}

registers_sizes = {"EAX": 32, "EBX": 32, "ECX": 32, "EDX": 32, "ESI": 32, "EDI": 32, "ESP": 32, "EBP": 32,
                   "AX": 16, "BX": 16, "CX": 16, "DX": 16, "SI": 16, "DI": 16, "SP": 16, "BP": 16,
                   "AL": 8, "BL": 8, "CL": 8, "DL": 8, "AH": 8, "BH": 8, "CH": 8, "DH": 8,
                   "SS": 0, "DS": 0, "CS": 0, "ES": 0, "FS": 0, "GS": 0}


def get_operand_list(operand):
    if operand not in operand_map:
        return operand.split("/")
    return operand_map.get(operand, [operand])

file_path = os.path.join(os.getcwd(), "index.html")

with open(file_path, "r") as file:
    soup = BeautifulSoup(file, "html.parser")

columns_to_extract = {"po": 2, "test": 9, "mnemonic": 10, "op1": 11, "op2": 12, "op3": 13, "op4": 14, "o": 4}

rows = soup.select("tbody tr")
extracted_data = {}
names_set = set([])
names_set2 = set([])

for row in rows:
    cells = row.find_all("td")
    if len(cells) > max(columns_to_extract.values()):
        name = cells[columns_to_extract["mnemonic"]].get_text(strip=True)

        if not name.isupper():
            name = cells[columns_to_extract["mnemonic"] - 1].get_text(strip=True)

        data = {
            "code": cells[columns_to_extract["po"]].get_text(strip=True),
            "op1": get_operand_list(cells[columns_to_extract["op1"]].get_text(strip=True)),
            "op2": get_operand_list(cells[columns_to_extract["op2"]].get_text(strip=True)),
            "op3": get_operand_list(cells[columns_to_extract["op3"]].get_text(strip=True)),
            "op4": get_operand_list(cells[columns_to_extract["op4"]].get_text(strip=True)),
            "o": cells[columns_to_extract["o"]].get_text(strip=True)
        }

        if name == "RETN":
            name = "RET"

        operands = data["op1"] + data["op2"] + data["op3"] + data["op4"]

        if name in ["MUL", "IMUL", "DIV", "IDIV"]:
            data["op1"] = data["op3"]
            data["op2"] = [""]
            data["op3"] = [""]
            data["op4"] = [""]

        if name == "ENTER":
            data["op1"] = data["op2"]
            data["op2"] = data["op3"]
            data["op3"] = [""]
            data["op4"] = [""]

        if name in ["PUSHA", "PUSHAD", "POPA", "POPAD", "LEAVE"]:
            data["op1"] = [""]
            data["op2"] = [""]
            data["op3"] = [""]
            data["op4"] = [""]

        if len(operands) != 0:
            num = max((int(''.join(c for c in s if c.isdigit())) if any(c.isdigit() for c in s) else 0) for s in operands)
                
        if "+r" in data["code"]:
            code = data["code"][:-2]
            
            for i in range(8):
                data["code"] = hex(int(code, 16) + i)[2:].upper()
                data["op1"] = register__id_map[i]

                if len(name) != 0 and "nop" not in name.lower():
                    if name not in list(extracted_data.keys()):   
                        extracted_data[name] = []

                    if data["code"] != "":
                        extracted_data[name].append(copy.deepcopy(data))

        elif len(name) != 0:
            if name not in list(extracted_data.keys()):   
                extracted_data[name] = []

            if data["code"] != "":
                extracted_data[name].append(copy.deepcopy(data))

        if data["op3"][0] != "":
            names_set.add(name)

print(names_set)
with open('Opcodes_Parsed.json', "w", encoding="utf-8") as json_file:
    json.dump(extracted_data, json_file, indent=4)