# A
total_gb = int(input("total gb: "))
available_gb = int(input("available gb: "))
if total_gb == available_gb:
    print("Equal")
 
# B
total = 0
for i in range(3):
    value = float(input("Value: "))
    total = total + value
print(f"total: {total}")
# C
number = int(input("Positive number: "))
while number <= 0:
    number = int(input("Positive number: "))
    print("Try again")
