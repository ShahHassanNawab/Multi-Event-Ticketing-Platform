
import csv
import random
from pathlib import Path
from datetime import date, timedelta
from faker import Faker

# ==========================================
# 1. DATASET CONFIGURATION
# ==========================================

TOTAL_CUSTOMERS = 20_000
RANDOM_SEED = 42

random.seed(RANDOM_SEED)

fake = Faker("en_IN")
fake.seed_instance(RANDOM_SEED)

# ==========================================
# 2. ASK USER FOR DATASET SIZE
# ==========================================

print("\n====================================")
print("       DATASET GENERATOR")
print("====================================")

print("Available dataset sizes:")
print("1. 10K")
print("2. 25K")
print("3. 40K")
print("4. 50K")
print("5. 100K")
print("6. Custom size")

while True:
    try:
        choice = int(input("\nSelect an option (1-6): "))

        if choice == 1:
            TOTAL_BOOKINGS = 10_000
        elif choice == 2:
            TOTAL_BOOKINGS = 25_000
        elif choice == 3:
            TOTAL_BOOKINGS = 40_000
        elif choice == 4:
            TOTAL_BOOKINGS = 50_000
        elif choice == 5:
            TOTAL_BOOKINGS = 100_000
        elif choice == 6:
            TOTAL_BOOKINGS = int(input("Enter number of bookings: "))

            if TOTAL_BOOKINGS <= 0:
                print("Please enter a positive number.")
                continue
        else:
            print("Invalid option. Try again.")
            continue

        break

    except ValueError:
        print("Please enter a valid number.")

# ==========================================
# 3. EVENT INFORMATION
# ==========================================

events = [
    (101, "Music Concert"),
    (102, "Cricket Match"),
    (103, "Football Match"),
    (104, "Tech Conference"),
    (105, "Art Exhibition"),
    (106, "Business Seminar"),
    (107, "Food Festival"),
    (108, "Gaming Tournament"),
    (109, "Photography Workshop"),
    (110, "Science Exhibition"),
    (111, "Book Fair"),
    (112, "University Festival"),
    (113, "Drama Show"),
    (114, "Movie Premiere"),
    (115, "Startup Conference"),
    (116, "Cultural Festival"),
    (117, "Robotics Competition"),
    (118, "AI Workshop"),
    (119, "Sports Tournament"),
    (120, "Education Expo")
]

payment_statuses = ["Paid", "Pending", "Cancelled"]

# ==========================================
# 4. GENERATE CUSTOMER PROFILES
# ==========================================

print("\nGenerating customer profiles...")

customer_count = min(TOTAL_CUSTOMERS, TOTAL_BOOKINGS)

customers = []

for customer_id in range(1, customer_count + 1):

    customers.append({
        "Customer_ID": customer_id,
        "Customer_Name": fake.name()
    })

print(f"{len(customers):,} customers generated.")

# ==========================================
# 5. CREATE OUTPUT DIRECTORY
# ==========================================

project_root = Path(__file__).resolve().parent.parent

data_folder = project_root / "data"
data_folder.mkdir(parents=True, exist_ok=True)

csv_file = data_folder / f"bookings_{TOTAL_BOOKINGS // 1000}k.csv"

# ==========================================
# 6. GENERATE BOOKING RECORDS
# ==========================================

print("\nGenerating booking records...")

start_date = date(2025, 1, 1)
end_date = date(2026, 12, 22)

date_range = (end_date - start_date).days

columns = [
    "Booking_ID",
    "Customer_ID",
    "Customer_Name",
    "Event_ID",
    "Event_Name",
    "Ticket_Quantity",
    "Booking_Date",
    "Payment_Status"
]

with open(csv_file, "w", newline="", encoding="utf-8") as file:

    writer = csv.DictWriter(file, fieldnames=columns)

    writer.writeheader()

    for i in range(TOTAL_BOOKINGS):

        customer = random.choice(customers)

        event_id, event_name = random.choice(events)

        booking_date = start_date + timedelta(
            days=random.randint(0, date_range)
        )

        booking = {
            "Booking_ID": 100001 + i,
            "Customer_ID": customer["Customer_ID"],
            "Customer_Name": customer["Customer_Name"],
            "Event_ID": event_id,
            "Event_Name": event_name,
            "Ticket_Quantity": random.randint(1, 5),
            "Booking_Date": booking_date.isoformat(),
            "Payment_Status": random.choice(payment_statuses)
        }

        writer.writerow(booking)

# ==========================================
# 7. DISPLAY GENERATION SUMMARY
# ==========================================

print("\n====================================")
print("       DATASET GENERATED!")
print("====================================")

print(f"Total bookings: {TOTAL_BOOKINGS:,}")
print(f"Total customers: {len(customers):,}")
print(f"Total events: {len(events)}")

print(f"\nCSV file saved at:\n{csv_file}")

print("\nDataset generation completed successfully!")
