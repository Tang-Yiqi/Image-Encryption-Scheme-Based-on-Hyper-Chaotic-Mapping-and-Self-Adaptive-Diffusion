#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>
using namespace std;
struct SGrayScaleNum
{
    short GrayScale;//grayscale
    double num;//quantity of this grayscale
};
bool CompareGrayScale(SGrayScaleNum a , SGrayScaleNum b)
{
    return a.GrayScale < b.GrayScale;
}
bool CompareNum(SGrayScaleNum a , SGrayScaleNum b)
{
    if(a.num == b.num)
    {
        return a.GrayScale < b.GrayScale;
    }
    return a.num < b.num;
}
vector<short> GetMapping(SGrayScaleNum GrayScaleNum[] , short GrayScale)//Get the mapping relationship
{
    sort(GrayScaleNum , GrayScaleNum + 256 , CompareNum);//Each grayscale is arranged in ascending order of the number of occurrences
    vector<short> mapping(256);
    int left = GrayScale - 1 , right = GrayScale + 1;
    int i = 0;
    
    mapping[GrayScale] = GrayScaleNum[i].GrayScale;//The ones that are closer to the previous gray level have a smaller existing quantity
    i++;
    while(left >= 0 || right <= 255)
    {
        if(left >= 0)
        {
            mapping[left] = GrayScaleNum[i].GrayScale;
            i++;
        }
        if(right <= 255)
        {
            mapping[right] = GrayScaleNum[i].GrayScale;
            i++;
        }
        left--;
        right++;
    }
    sort(GrayScaleNum , GrayScaleNum + 256 , CompareGrayScale);//Rearrange according to the gray level
    return mapping;
}
const double pi = M_PI;
double DoubleModOne(double value)
{
    return abs(value - double(int(value)));
}
void IterationFunction(double& x , double& y , double alpha , double beta)
{
    double bias = 1e8;
    double NewX = x * x - (beta + bias) * cos(2 * pi * x) - (alpha + bias) * exp(-0.2 * sqrt(0.5 * x * x + 0.5 * y * y));
    double NewY = y * y - (beta + bias) * cos(2 * pi * y) - (alpha + bias) * exp(0.5 * cos(2 * pi * x) + 0.5 * cos(2 * pi * y)) + exp(1);
    x = DoubleModOne(NewX);
    y = DoubleModOne(NewY);
}
vector<vector<short>> ReadImageFromCSV(string path)
{
    vector<vector<short>> image;
    ifstream fin(path);
    
    string TempLine;
    while(getline(fin , TempLine))
    {
        vector<short> PixelLine;
        short TempPixel = 0;
        for(string::iterator i = TempLine.begin() ; i != TempLine.end() ; i++)
        {
            if(*i == ',')
            {
                PixelLine.push_back(TempPixel);
                TempPixel = 0;
            }
            else
            {
                TempPixel *= 10;
                TempPixel += *i - '0';
            }
        }
        PixelLine.push_back(TempPixel);
        
        image.push_back(PixelLine);
    }
    cout << image.size() << "\n" << image[0].size();
    return image;
}
int main()
{
    const bool AddChaotic = true;   //Whether to incorporate chaos during diffusion
    
    double x = 0.5 , y = 0.5;
    double alpha = 1 , beta = 1;
    
    double ChaoticSeries[256] = {0};
    if(AddChaotic)
    {
        for(int i = 1 ; i <= 1000 ; i++)
        {
            IterationFunction(x , y , alpha , beta);
        }
        for(int i = 0 ; i < 256 ; i++)
        {
            IterationFunction(x , y , alpha , beta);
            ChaoticSeries[i] = x;
            cout << x << endl;
        }
    }
    string path = "FilePath";//Change to the path of the current folder
    
    //Read the original image (the original image needs to be converted to csv)
    vector<vector<short>> ImageMatrix = ReadImageFromCSV(path + "original.csv");
    
    
    long height = ImageMatrix.size();
    long width = ImageMatrix.front().size();


//----------------------------------------------------------------
//----------------------------------------------------------------
//Diffusion process
    SGrayScaleNum GrayScaleNum[256];
    for(int i = 0 ; i <= 255 ; i++)
    {//init
        GrayScaleNum[i].GrayScale = i;
        GrayScaleNum[i].num = ChaoticSeries[i];
    }


    vector<short> mapping;
    vector<vector<short>> NewImageMatrix(height , vector<short>(width));
    for(int i = 0 ; i < height ; i++)
    {
        if(i == 0)
        {
            NewImageMatrix[i][0] = ImageMatrix[i][0];
        }
        else
        {
            mapping = GetMapping(GrayScaleNum , ImageMatrix[i - 1][0]);
            NewImageMatrix[i][0] = mapping[ImageMatrix[i][0]];
        }
        GrayScaleNum[NewImageMatrix[i][0]].num += 1;

        for(int j = 1 ; j < width ; j++)
        {
            mapping = GetMapping(GrayScaleNum , ImageMatrix[i][j - 1]);
            NewImageMatrix[i][j] = mapping[ImageMatrix[i][j]];
            GrayScaleNum[NewImageMatrix[i][j]].num += 1;
        }
    }

    ofstream fout(path + "DiffusedImage.csv");
    for(int i = 0 ; i < height ; i++)
    {
        for(int j = 0 ; j < width ; j++)
        {
            fout << NewImageMatrix[i][j];
            if(j != width - 1)
            {
                fout << ',';
            }
        }
        fout << '\n';
    }

//----------------------------------------------------------------
//----------------------------------------------------------------
//Restore the diffusion process
    for(int i = 0 ; i <= 255 ; i++)
    {//init
        GrayScaleNum[i].GrayScale = i;
        GrayScaleNum[i].num = ChaoticSeries[i];
    }

    vector<vector<short>> OldImageMatrix(height , vector<short>(width));

    for(int i = 0 ; i < height ; i++)
    {
        if(i == 0)
        {
            OldImageMatrix[i][0] = NewImageMatrix[i][0];
        }
        else
        {
            mapping = GetMapping(GrayScaleNum , ImageMatrix[i - 1][0]);
            for(int k = 0 ; k < 256 ; k++)
            {
                if(NewImageMatrix[i][0] == mapping[k])
                {
                    OldImageMatrix[i][0] = k;
                    break;
                }
            }
        }
        GrayScaleNum[NewImageMatrix[i][0]].num += 1;

        for(int j = 1 ; j < width ; j++)
        {
            mapping = GetMapping(GrayScaleNum , ImageMatrix[i][j - 1]);
            for(int k = 0 ; k < 256 ; k++)
            {
                if(NewImageMatrix[i][j] == mapping[k])
                {
                    OldImageMatrix[i][j] = k;
                    break;
                }
            }
            GrayScaleNum[NewImageMatrix[i][j]].num += 1;
        }
    }
    ofstream fout2(path + "DiffusionRestoredImage.csv");
    for(int i = 0 ; i < height ; i++)
    {
        for(int j = 0 ; j < width ; j++)
        {
            fout2 << OldImageMatrix[i][j];
            if(j != width - 1)
            {
                fout2 << ',';
            }
        }
        fout2 << '\n';
    }
    
}
