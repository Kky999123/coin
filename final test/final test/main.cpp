#include "preprocess.hpp"
#include "histogram.hpp"
#include "utils.hpp"
#include "Classify.hpp"

int main()
{
    int hue_bin = 32;
    Mat image = imread("C:/Users/ekys0/Downloads/coins/9.png", 1);
    CV_Assert(image.data);

    Mat th_img = preprocessing(image);
    vector<RotatedRect> circles = find_coins(th_img);
    vector<Mat> coins_img = make_coinImg(image, circles);
    vector<Mat> coins_hist = calc_coin_histo(coins_img, hue_bin);

    int Ncoins[4] = { 0 };
    vector<int> groups = grouping(coins_hist);
    classify_coins(circles, groups, Ncoins);
    int coin_count = calc_coins(Ncoins);

    String str = cv::format("total coin: %d Won", coin_count);
    cout << str << endl;
    putText(image, str, Point(10, 50), 1, 2, Scalar(0, 200, 0), 2);

    draw_circle(image, circles, groups);
    imshow("결과 영상", image);
    waitKey();
    return 0;
}