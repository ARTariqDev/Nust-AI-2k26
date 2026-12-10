test = int(input(""))

while (test):
    storage_used = float(input("Storage used (GB): "))
    capacity = float(input("Drive capacity (GB): "))
    usage_percent = (storage_used / capacity) * 100
    
    if usage_percent < 40:
        print("Storage status: OK")
    elif usage_percent < 90:
        print("Storage status: Warning")
    else:
        print("Storage status: Critical")
    test -= 1
