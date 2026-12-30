import csv
import random

RECORDS = 12

# Generate 24 unique IDs
ids = random.sample(range(1, 1000000), RECORDS * 2)

for file_idx in range(2):
    filename = f"input{file_idx + 1}.csv"

    with open(filename, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)

        writer.writerow(["ID", "gender", "phone"])

        for i in range(RECORDS):
            idx = file_idx * RECORDS + i

            ID = f"{ids[idx]:06d}"
            gender = random.choice(["M", "F"])
            phone = f"090000{1000 + idx:04d}"

            writer.writerow([ID, gender, phone])

    print(f"[success] Generated {filename}")