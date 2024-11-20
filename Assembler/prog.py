from bs4 import BeautifulSoup

with open ('index.html', 'r') as file:
    html_content = file.read()

# Parse the HTML
soup = BeautifulSoup(html_content, 'html.parser')

# Find the table headers to identify column indices
header_row = soup.find('thead').find('tr')
headers = [header.text.strip().lower().replace(' ', '_') for header in header_row.find_all('th')]

# Columns we want to extract
required_columns = ['mnemonic', 'po', 'op1', 'op2', 'op3', 'op4']
#required_columns = ['mnemonic', 'po']
column_indices = {col: headers.index(col) for col in required_columns}

# Extract data from the rows in the table body
rows = soup.find_all('tbody')  # Multiple `<tbody>` elements

'''
    'r64': 'Q',  # 64-bit register (x86-64)
    'imm64': 'Q',# Immediate value for 64-bit operand
    'r/m64': 'Q', # Memory or register of 64-bit size
    'RAX': 'Q',   # RAX register (64-bit)
'''

operand_size_suffix = {
    'r8': 'B',   # 8-bit register
    'r16': 'W',  # 16-bit register
    'r32': 'L',  # 32-bit register
    'r64': 'Q',  # 64-bit register (x86-64)
    'imm8': 'B', # Immediate value for 8-bit operand
    'imm16': 'W',# Immediate value for 16-bit operand
    'imm32': 'L',# Immediate value for 32-bit operand
    'imm64': 'Q',# Immediate value for 64-bit operand
    'r/m8': 'B', # Memory or register of 8-bit size
    'r/m16/32': 'L', # Memory or register of 16/32-bit size
    'r/m64': 'Q', # Memory or register of 64-bit size
    'AL': 'B',    # AL register (8-bit)
    'AX': 'W',    # AX register (16-bit)
    'EAX': 'L',   # EAX register (32-bit)
    'RAX': 'Q',   # RAX register (64-bit)
}

def get_add_suffix(op1, op2):
    """
    Given operand types op1 and op2, return the correct suffix for the ADD instruction.
    """
    B_list = ['r8', 'imm8', 'r/m8', 'AL']
    W_list = ['r16', 'imm16', 'AX']
    L_list = ['r32', 'imm32', 'r/m16/32', 'EAX']
    Q_list = ['r64', 'imm64', 'r/m64', 'RAX']
    
    if op1 in Q_list or op2 in Q_list:
        return 'Q'
    
    elif op1 in L_list or op2 in L_list:
        return 'L'
    
    elif op1 in W_list or op2 in W_list:
        return 'W'
    
    elif op1 in B_list or op2 in B_list:
        return 'B'
    
    return ''

data = []
for tbody in rows:
    for row in tbody.find_all('tr'):
        cells = row.find_all('td')
        # Append data only if the row contains sufficient cells
        if len(cells) >= len(headers):
            data.append({
                col: cells[idx].get_text(strip=True) if idx < len(cells) else ''
                for col, idx in column_indices.items()
            })

# Print the extracted data

print(data)

with open ('opcodes.txt', 'w') as file:
    file.write('')

with open ('opcodes.txt', 'a') as file:
    for entry in data:
        parameterCount = 0

        if entry['mnemonic'].lower() == 'call':
            pass
        suffix = get_add_suffix(entry['op1'], entry['op2'])

        if entry['mnemonic'].lower() == 'retn':
            entry['mnemonic'] = 'RET'
            
        for dataPoint in entry:
            if dataPoint.startswith("op") and entry[dataPoint] != '':
                parameterCount += 1

        if(entry['po'] != ''):
            file.write(f"{entry['mnemonic']}{suffix}:{entry['po']}:{parameterCount}\n")

            if suffix == 'B':
                file.write(f"{entry['mnemonic']}:{entry['po']}:{parameterCount}\n")