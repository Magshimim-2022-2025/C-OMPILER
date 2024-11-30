import json

file_path = "Opcodes.json"
with open(file_path, "r") as f:
    data = json.load(f)

instructions = []

for instruction in data["InstructionSet"]["Instruction"]:
    current_form = instruction.get("InstructionForm")

    if isinstance(current_form, dict):
        current_form = [current_form]

    instruction_name = instruction.get("_name")

    current_data = {
        "Name": instruction_name,
        "Options": []
    }

    for form in current_form:
        gas_name = form.get("_gas-name")

        operands = form.get("Operand", [])
        if isinstance(operands, dict):
            operands = [operands]

        encodings = form.get("Encoding")

        instruction_data = {
            "GasName": gas_name,
            "Operands": [operand.get("_type") for operand in operands],
            "Encodings": encodings,
        }
        current_data["Options"].append(instruction_data)

    instructions.append(current_data)

output_file_path = "Opcodes_Parsed.json"
with open(output_file_path, "w") as outfile:
    json.dump(instructions, outfile, indent=4)

print(f"Data has been successfully saved to {output_file_path}.")
