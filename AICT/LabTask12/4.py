import sys

INTERACTIVE = sys.stdin.isatty()

def read_prompt(prompt):
    if INTERACTIVE:
        return input(prompt)
    return input()


test_cases = int(read_prompt("Number of test cases: "))
while test_cases <= 0:
    print("Number of test cases must be greater than zero.")
    test_cases = int(read_prompt("Number of test cases: "))

for case_number in range(1, test_cases + 1):
    print(f"\n Test Case {case_number} ")

    number_of_files = int(read_prompt("Number of files: "))
    while number_of_files <= 0:
        print("Number of files must be greater than zero.")
        number_of_files = int(read_prompt("Number of files: "))

    available_gb = float(read_prompt("Available storage (GB): "))
    while available_gb <= 0:
        print("Available storage must be positive.")
        available_gb = float(read_prompt("Available storage (GB): "))

    speed_mbps = float(read_prompt("Transfer speed (Mbps): "))
    while speed_mbps <= 0:
        print("Transfer speed must be positive.")
        speed_mbps = float(read_prompt("Transfer speed (Mbps): "))

    total_mb = 0
    for file_number in range(1, number_of_files + 1):
        file_mb = float(read_prompt("Size of file " + str(file_number) + " (MB): "))
        while file_mb <= 0:
            print("File size must be positive.")
            file_mb = float(read_prompt("Re-enter file size (MB): "))
        total_mb = total_mb + file_mb

    total_gb = total_mb / 1024
    transfer_seconds = (total_mb * 8) / speed_mbps

    if total_gb <= available_gb:
        print("Storage result: FITS")
        print("Remaining GB:", round(available_gb - total_gb, 2))
    else:
        print("Storage result: DOES NOT FIT")
        print("Shortfall GB:", round(total_gb - available_gb, 2))

    if transfer_seconds < 60:
        print("Transfer category: short")
    elif transfer_seconds <= 600:
        print("Transfer category: moderate")
    else:
        print("Transfer category: long")