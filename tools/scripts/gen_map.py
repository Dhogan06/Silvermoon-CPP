#!/usr/bin/env python3
def gen_data():
    data = []
    for y in range(5):
        line = ""
        for x in range(5):
            line += "0 "
        data.append(line + "\n")
    return data

def write_file(file_name, data):
    with open(file_name, "w") as file:
        for line in data:
            file.write(line)

def main():
    data = gen_data
    write_file("map.txt", gen_data())


if __name__ == "__main__":
    main()