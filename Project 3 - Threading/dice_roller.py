# A dice roller that uses multiple threads to simulate rolling multiple dice concurrently

import threading
import random

# Number of threads and rolls per thread
NUM_THREADS = 3
ROLLS_PER_THREAD = 10000

# Shared variables 
dice_counts = [0, 0, 0, 0, 0, 0] # List to store the count of each dice value (1-6)
total_rolls = 0 # Total number of rolls across all threads

# Mutex lock to protect shared variables
lock = threading.Lock()

# Function to simulate dice rolls 
def simulate_rolls():
    global total_rolls
    for _ in range(ROLLS_PER_THREAD):
        roll = random.randint(1, 6)
        # Critical Section
        with lock:
            dice_counts[roll - 1] += 1 # Increment the count for the rolled dice value
            total_rolls += 1 # Increment the total number of rolls
        # End of Critical Section

# Create worker threads
threads = []

for _ in range(NUM_THREADS):
    thread = threading.Thread(target=simulate_rolls)
    threads.append(thread)

# Start worker threads
for thread in threads:
    thread.start()

# Wait for all threads to complete
for thread in threads:
    thread.join()

# Print results
print("Total rolls:", total_rolls)
for i in range(6):
    print(f"Dice Value {i + 1}: {dice_counts[i]}")

print("Verified Roll Count:", sum(dice_counts))