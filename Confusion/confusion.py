import matplotlib
import numpy as np
import pandas as pd
import matplotlib.pyplot as plt
from math import cos , exp , sqrt , pi
import cv2
matplotlib.use('TkAgg')

def IterationFunction(x , y , alpha , beta , bias = 1e8):
    NewX = x * x - (bias + beta) * cos(2 * pi * x) - (bias + alpha) * exp(-0.2 * sqrt(0.5 * x**2 + 0.5 * y**2))
    NewY = y * y - (bias + beta) * cos(2 * pi * y) - (bias + alpha) * exp(0.5 * cos(2 * pi * x) + 0.5 * cos(2 * pi * y)) + exp(1)
    NewX %= 1
    NewY %= 1
    return NewX , NewY

def ChaoticMatrix(x0, y0, alpha, beta, height , width):#Generate chaotic matrix
    x = x0
    y = y0
    for i in range(1000):#Enter chaotic state
        [x , y] = IterationFunction(x , y , alpha , beta)

    ChaoticValues = []#Chaotic sequence
    NeededNum = height * width * 2#Number of chaotic values needed to fill chaotic matrices X and Y
    HadNum = 0
    while HadNum < NeededNum:
        ChaoticValues.append(x)
        ChaoticValues.append(y)
        HadNum += 2
        [x, y] = IterationFunction(x, y, alpha, beta)

    MatrixX = np.zeros((height , width))#Chaotic matrix X
    MatrixY = np.zeros((height , width))#Chaotic matrix Y

    ChaoticValuesIndex = 0#Index of unused chaotic values
    for i in range(height):#Fill chaotic matrix X
        for j in range(width):
            MatrixX[i][j] = ChaoticValues[ChaoticValuesIndex]
            ChaoticValuesIndex += 1

    for i in range(height):#Fill chaotic matrix Y
        for j in range(width):
            MatrixY[i][j] = ChaoticValues[ChaoticValuesIndex]
            ChaoticValuesIndex += 1

    return MatrixX , MatrixY

def Rank2D(matrix , height , width):#Rank 2D matrix, return 1D sequence
    matrix = matrix.flatten()#Flatten
    TempMatrix = pd.DataFrame(matrix)
    MatrixIndex = TempMatrix.rank(method = 'first')#Rank, for duplicate data, the one that appears first has a smaller rank
    return MatrixIndex.to_numpy() - 1#After converting from pandas to numpy framework, ranking starts from 0 instead of 1


def confuse(MatrixImage , ChaoticMatrixX , ChaoticMatrixY , height , width):#confuse
    MatrixS = np.multiply(ChaoticMatrixX , ChaoticMatrixY)
    MatrixIndex = Rank2D(matrix = MatrixS , height = height , width = width)
    TempImage = MatrixImage.flatten()
    result = np.zeros(height * width)
    for i in range(height * width):
        result[i] = TempImage[int(MatrixIndex[i])]#Map according to rank
    return np.reshape(result , (height , width))

def order(MatrixImage , ChaoticMatrixX , ChaoticMatrixY , height , width):#Restore confusion
    MatrixS = np.multiply(ChaoticMatrixX , ChaoticMatrixY)
    MatrixIndex = Rank2D(matrix = MatrixS , height = height , width = width)
    TempImage = MatrixImage.flatten()
    result = np.zeros(height * width)
    for i in range(height * width):
        result[int(MatrixIndex[i])] = TempImage[i]#Restore according to rank
    return np.reshape(result , (height , width))

ImagePath = "black.png"
image = cv2.imread(ImagePath, cv2.IMREAD_GRAYSCALE)
plt.imshow(X = image , cmap = 'gray')
plt.title('original(diffused image)')
plt.show()


height = image.shape[0]
width = image.shape[1]

MatrixX , MatrixY = ChaoticMatrix(x0 = 0.1 , y0 = 0.2 , alpha = 0.6 , beta = 6 , height = height , width = width)#Get chaotic matrices X and Y

ConfusedImage = confuse(MatrixImage = image , ChaoticMatrixX = MatrixX , ChaoticMatrixY = MatrixY , height = height , width = width)#confuse the image
plt.imshow(ConfusedImage , cmap = 'gray')
cv2.imwrite('NewConfusedImage.png' , ConfusedImage)
plt.title('confused image')
plt.show()

OrderedImage = order(MatrixImage = ConfusedImage , ChaoticMatrixX = MatrixX , ChaoticMatrixY = MatrixY , height = height , width = width)#Restore the confused image
plt.imshow(OrderedImage , cmap = 'gray')
plt.title('confusion restored image')
plt.show()
