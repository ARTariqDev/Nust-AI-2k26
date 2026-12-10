number_of_files = int(input("How many files? "))
total_mb = 0
 
for file_number in range(1, number_of_files + 1):
    file_mb = float(input("Enter size for file " + str(file_number) + " (MB): "))
    total_mb = total_mb + file_mb
 
print("Total size (MB):", total_mb)
