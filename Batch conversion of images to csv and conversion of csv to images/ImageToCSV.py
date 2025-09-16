import matplotlib
import numpy as np
import os
import matplotlib.pyplot as plt
import cv2
matplotlib.use('TkAgg')

path = ''#the path of image files

for file in os.listdir(path):
    if file.endswith('.bmp') or file.endswith('.tif') or file.endswith('.tiff') and (not file.startswith('.')):
        image = cv2.imread(path + '/' + file, cv2.IMREAD_GRAYSCALE)
        plt.imshow(image, cmap='gray')
        OutputName = file
        while not OutputName.endswith('.'):
            OutputName = OutputName[:-1]

        height = image.shape[0]
        width = image.shape[1]
        with open(OutputName + 'csv' , 'w') as file:
            for i in range(height):
                for j in range(width):
                    file.write(str(image[i][j]))
                    if j != width - 1:
                        file.write(',')
                file.write('\n')

