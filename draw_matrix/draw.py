import re
import serial
import numpy as np
import matplotlib
matplotlib.use('Agg') 
import seaborn as sns
import matplotlib.pyplot as plt

PORT = 'COM6'    
BAUDRATE = 115200

labels = ['cp1', 'cp2', 'cp3', 'cp4', 'cp5', 'cp6']
true_labels = ['x-y', 'x-a', 'y-y', 'y-a', 'z-y', 'z-a']
predicted_labels = ['x-y', 'x-a', 'y-y', 'y-a', 'z-y', 'z-a']
matrix_rows = []

print(f"Listening on {PORT} for confusion matrix data...")

try:
    with serial.Serial(PORT, BAUDRATE, timeout=1) as ser:
        while len(matrix_rows) < 6:
            line = ser.readline().decode('utf-8', errors='replace').strip()
            if not line:
                continue
            
            print(f"Received: {line}")

            if any(line.startswith(f"{label} ") for label in labels):
                row_data = line.split(maxsplit=1)[1]
                numbers = [int(n) for n in re.findall(r'-?\d+', row_data)]
                
                if len(numbers) == 6:
                    matrix_rows.append(numbers)

except serial.SerialException as e:
    print(f"Serial error: {e}")
    exit()

confusion_matrix = np.array(matrix_rows)
print("\nParsed NumPy Array:")
print(confusion_matrix)

plt.figure(figsize=(8, 6))
sns.heatmap(
    confusion_matrix,
    annot=True,
    fmt='d',
    cmap='Blues',
    xticklabels=true_labels,
    yticklabels=predicted_labels
)
plt.xlabel('Predicted Label')
plt.ylabel('True Label')
plt.title('Confusion Matrix')
plt.tight_layout()
plt.savefig('confusion_matrix.png', dpi=300)
print("Saved heatmap to confusion_matrix.png")
