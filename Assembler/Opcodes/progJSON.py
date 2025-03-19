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

        if gas_name.upper() != instruction_name and len(instruction_data["Operands"]) != 0:
            num = max((int(''.join(c for c in s if c.isdigit())) if any(c.isdigit() for c in s) else 0) for s in instruction_data["Operands"])

            if str(num) == "64" and not gas_name[-1] == "q":
                instruction_data["GasName"] = instruction_data["GasName"][:-1] + "q"

            elif str(num) == "32" and not gas_name[-1] == "l":
                instruction_data["GasName"] = instruction_data["GasName"][:-1] + "l"

            elif str(num) == "16" and not gas_name[-1] == "w":
                instruction_data["GasName"] = instruction_data["GasName"][:-1] + "w"

            elif str(num) == "8" and not gas_name[-1] == "b":
                instruction_data["GasName"] = instruction_data["GasName"][:-1] + "b"

        current_data["Options"].append(instruction_data)

    instructions.append(current_data)

output_file_path = "Opcodes_Parsed.json"
with open(output_file_path, "w") as outfile:
    json.dump(instructions, outfile, indent=4)

print(f"Data has been successfully saved to {output_file_path}.")
