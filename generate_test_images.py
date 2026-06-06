#!/usr/bin/env python3
import cv2
import numpy as np

def generate_test_jpg():
    """生成通用测试图片 - 用于测试基本功能"""
    img = np.zeros((480, 640, 3), dtype=np.uint8)
    
    # 绘制渐变背景
    for i in range(480):
        for j in range(640):
            img[i, j] = [min(int(i/2), 255), min(int(j/2), 255), min(int((i+j)/4), 255)]
    
    # 添加一些彩色方块
    cv2.rectangle(img, (100, 100), (200, 200), (255, 0, 0), -1)
    cv2.rectangle(img, (300, 150), (450, 300), (0, 255, 0), -1)
    cv2.circle(img, (500, 400), 50, (0, 0, 255), -1)
    
    # 添加文字
    cv2.putText(img, "OpenCV Test", (50, 450), cv2.FONT_HERSHEY_COMPLEX, 2, (255, 255, 255), 3)
    
    cv2.imwrite("test.jpg", img)
    print("已生成 test.jpg - 通用测试图片")

def generate_shapes_jpg():
    """生成形状测试图片 - 用于形状检测"""
    img = np.ones((500, 500, 3), dtype=np.uint8) * 255
    
    # 绘制不同形状
    cv2.circle(img, (150, 150), 60, (255, 0, 0), -1)
    cv2.rectangle(img, (300, 80), (450, 230), (0, 255, 0), -1)
    
    # 绘制三角形
    pts = np.array([[150, 350], [200, 450], [100, 450]], np.int32)
    cv2.fillPoly(img, [pts], (0, 0, 255))
    
    # 绘制五边形
    pts = np.array([[375, 320], [450, 370], [425, 450], [325, 450], [300, 370]], np.int32)
    cv2.fillPoly(img, [pts], (255, 255, 0))
    
    # 添加标签
    cv2.putText(img, "Circle", (120, 230), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 0), 2)
    cv2.putText(img, "Rectangle", (310, 250), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 0), 2)
    cv2.putText(img, "Triangle", (100, 470), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 0), 2)
    cv2.putText(img, "Pentagon", (315, 470), cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 0, 0), 2)
    
    cv2.imwrite("shapes.jpg", img)
    print("已生成 shapes.jpg - 形状检测测试图片")

def generate_document_jpg():
    """生成文档测试图片 - 用于文档扫描"""
    img = np.ones((600, 800, 3), dtype=np.uint8) * 200
    
    # 创建模拟文档区域
    pts = np.array([[100, 50], [700, 80], [680, 550], [80, 520]], np.int32)
    cv2.fillPoly(img, [pts], (255, 255, 255))
    
    # 添加文档内容
    cv2.putText(img, "Document Scanner Test", (150, 150), cv2.FONT_HERSHEY_COMPLEX, 1.5, (0, 0, 0), 2)
    cv2.putText(img, "This is a sample document page.", (150, 200), cv2.FONT_HERSHEY_SIMPLEX, 1, (50, 50, 50), 1)
    cv2.putText(img, "OpenCV Document Scanner Project", (150, 250), cv2.FONT_HERSHEY_SIMPLEX, 1, (50, 50, 50), 1)
    
    # 添加一些线条模拟表格
    cv2.line(img, (150, 300), (600, 300), (0, 0, 0), 2)
    cv2.line(img, (150, 350), (600, 350), (0, 0, 0), 1)
    cv2.line(img, (150, 400), (600, 400), (0, 0, 0), 1)
    cv2.line(img, (280, 300), (280, 400), (0, 0, 0), 2)
    cv2.line(img, (410, 300), (410, 400), (0, 0, 0), 2)
    
    cv2.imwrite("document.jpg", img)
    print("已生成 document.jpg - 文档扫描测试图片")

def generate_car_jpg():
    """生成汽车测试图片 - 用于车牌检测"""
    img = np.ones((400, 600, 3), dtype=np.uint8) * 150
    
    # 绘制简单的汽车轮廓
    cv2.rectangle(img, (100, 180), (500, 350), (100, 100, 100), -1)
    cv2.circle(img, (180, 350), 40, (30, 30, 30), -1)
    cv2.circle(img, (420, 350), 40, (30, 30, 30), -1)
    
    # 绘制车窗
    cv2.rectangle(img, (200, 100), (400, 180), (150, 200, 255), -1)
    
    # 绘制车牌区域
    cv2.rectangle(img, (250, 280), (350, 320), (255, 255, 255), -1)
    
    # 添加车牌字符
    cv2.putText(img, "ABC 123", (260, 310), cv2.FONT_HERSHEY_COMPLEX, 0.8, (0, 0, 0), 2)
    
    cv2.imwrite("car.jpg", img)
    print("已生成 car.jpg - 车牌检测测试图片")

if __name__ == "__main__":
    generate_test_jpg()
    generate_shapes_jpg()
    generate_document_jpg()
    generate_car_jpg()
    print("\n所有测试图片已生成完成！")
