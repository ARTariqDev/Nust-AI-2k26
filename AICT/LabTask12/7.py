clear = [25, 30, 42, -5, 35, 28]
rain = [45, 55, 0, 38, 62, 48]


def analyze_deliveries(label, readings):
    print(f"{label} Weather")

    #Activity A
    invalid_readings = []
    invalid_count = 0
    valid_readings = []

    for time in readings:
        if time <= 0 or time > 120:
            invalid_readings.append(time)
            invalid_count = invalid_count + 1
        else:
            valid_readings.append(time)

    print("Invalid readings:", invalid_readings)
    print("Invalid count:", invalid_count)

    #Activity B
    valid_count = 0
    total_time = 0
    late_count = 0

    for time in valid_readings:
        valid_count = valid_count + 1
        total_time = total_time + time
        if time > 40:
            late_count = late_count + 1

    average_time = total_time / valid_count
    late_percentage = (late_count / valid_count) * 100

    print(f"Average valid delivery time: {average_time:.2f} minutes")
    print(f"Late delivery percentage: {late_percentage:.2f}%\n")


analyze_deliveries("Clear", clear)
analyze_deliveries("Rainy", rain)