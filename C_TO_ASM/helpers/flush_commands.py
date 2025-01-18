initializer = "static const std::deque<std::string> commands = {"

with open("../commands.txt") as commands_file:

	for line in commands_file.readlines():
		initializer += (f'"{line.replace("\n", "")}",')

initializer = initializer[:-1] + "};"

with open("../commands.inc", "w") as inc_file:
	inc_file.write(initializer)

print(initializer)