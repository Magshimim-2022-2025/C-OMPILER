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
    "imm16/32": ["imm16", "imm32"]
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

def get_operand_list(operand):
    if operand not in operand_map:
        return operand.split("/")
    return operand_map.get(operand, [operand])

file_path = os.path.join(os.getcwd(), "index.html")

with open(file_path, "r") as file:
    soup = BeautifulSoup(file, "html.parser")

columns_to_extract = {"po": 2, "test": 9, "mnemonic": 10, "op1": 11, "op2": 12, "op3": 13, "op4": 14}

rows = soup.select("tbody tr")
extracted_data = {}

current_name = ""

for row in rows:
    cells = row.find_all("td")
    if len(cells) > max(columns_to_extract.values()):
        name = cells[columns_to_extract["mnemonic"]].get_text(strip=True)

        data = {
            "code": cells[columns_to_extract["po"]].get_text(strip=True),
            "op1": get_operand_list(cells[columns_to_extract["op1"]].get_text(strip=True)),
            "op2": get_operand_list(cells[columns_to_extract["op2"]].get_text(strip=True)),
            "op3": get_operand_list(cells[columns_to_extract["op3"]].get_text(strip=True)),
            "op4": get_operand_list(cells[columns_to_extract["op4"]].get_text(strip=True))
        }

        if name == "RETN":
            name = "RET"
            
        if not name.isupper():
            name = cells[columns_to_extract["mnemonic"] - 1].get_text(strip=True)

        if len(name) != 0 and "nop" not in current_name.lower():
            if name != current_name:
                current_name = name

            if name not in list(extracted_data.keys()):   
                extracted_data[current_name] = []

            if data["code"] != "":
                if "+r" in data["code"]:
                    code = data["code"][:-2]
                    for i in range(8):
                        modified_data = copy.deepcopy(data)
                        modified_data["code"] = hex(int(code, 16) + i)[2:].upper()
                        modified_data["op1"] = register__id_map[i]
                        extracted_data[current_name].append(modified_data)
                else:
                    extracted_data[current_name].append(copy.deepcopy(data))

with open('Opcodes_Parsed.json', "w", encoding="utf-8") as json_file:
    json.dump(extracted_data, json_file, indent=4)