import matplotlib
import numpy as np
import os
import matplotlib.pyplot as plt
import cv2
matplotlib.use('TkAgg')

path = ''#the path of CSV files

for file in os.listdir(path):
    if file.endswith('.csv') and (not file.startswith('.')):
        CSV = np.genfromtxt(file , delimiter=',')
        plt.imshow(CSV, cmap='gray')
        OutputName = file
        while not OutputName.endswith('.'):
            OutputName = OutputName[:-1]

        cv2.imwrite(OutputName + 'bmp', CSV)
        plt.show()

