"""Creates a synthetic course dataset. Usage: python data_scripts/generate_dataset.py 100000"""
import csv
import random
import sys
from pathlib import Path

DEPARTMENTS = ["CS", "MATH", "PHYS", "ENG", "BUS", "BIO", "CHEM", "STAT"]
TITLES = ["Algorithms", "Database Systems", "Networks", "Calculus", "Software Engineering",
          "Statistics", "Operating Systems", "Research Methods"]

count = int(sys.argv[1]) if len(sys.argv) > 1 else 100000
ids = list(range(count))
random.Random(2026).shuffle(ids)          # shuffled, so the plain BST is not a chain

Path("data").mkdir(exist_ok=True)
with open("data/courses.csv", "w", newline="") as f:
    out = csv.writer(f)
    out.writerow(["code", "title", "department", "instructor", "credits", "semester", "seats"])
    for i in ids:
        out.writerow([f"CRS{100000 + i}", f"{TITLES[i % 8]} Section {i % 20}", DEPARTMENTS[i % 8],
                      f"Instructor {i % 250}", 1 + i % 4, 1 + (i // 7) % 8, 10 + (i * 37) % 191])
print(f"Wrote {count} records to data/courses.csv")
