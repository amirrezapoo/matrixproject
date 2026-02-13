#include <iostream>
#include <fstream>
#include <cmath>
#include "matrix_library.hpp"

using namespace std;

int main() {
    ofstream out("report_sample.html");
    
    // ================= HTML HEADER =================
    out << "<!DOCTYPE html>";
    out << "<html lang='fa'>";
    out << "<head>";
    out << "<meta charset='UTF-8'>";
    out << "<meta name='viewport' content='width=device-width, initial-scale=1'>";
    out << "<link href='https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/css/bootstrap.min.css' rel='stylesheet'>";
    out << "<title>عملیات ماتریس و بردار</title>";
    out << "<style>";
    out << "body { background: linear-gradient(135deg, #667eea 0%, #764ba2 100%); font-family: 'Vazir', 'Tahoma', sans-serif; }";
    out << ".container { background: white; border-radius: 20px; box-shadow: 0 30px 60px rgba(0,0,0,0.3); padding: 30px; margin-top: 40px; margin-bottom: 40px; }";
    out << "h1, h2, h4 { color: #2c3e50; }";
    out << "h1 { border-bottom: 4px solid #667eea; display: inline-block; padding-bottom: 10px; margin-bottom: 30px; }";
    out << ".matrix-card { transition: transform 0.3s; border: none; border-radius: 15px; overflow: hidden; }";
    out << ".matrix-card:hover { transform: translateY(-5px); box-shadow: 0 20px 40px rgba(0,0,0,0.2); }";
    out << ".card-header { background: linear-gradient(45deg, #667eea, #764ba2); color: white; font-size: 20px; font-weight: bold; border-bottom: none; }";
    out << "table { margin-bottom: 0; border-radius: 10px; overflow: hidden; }";
    out << "table td { padding: 12px !important; font-size: 16px; }";
    out << ".dimension-badge { background: #ff6b6b; color: white; padding: 5px 15px; border-radius: 50px; font-size: 14px; display: inline-block; margin-top: 10px; }";
    out << ".input-section { border-right: 6px solid #28a745; background: #f8f9fa; padding: 20px; border-radius: 15px; margin-bottom: 20px; }";
    out << ".output-section { border-right: 6px solid #007bff; background: #f8f9fa; padding: 20px; border-radius: 15px; margin-bottom: 20px; }";
    out << ".math-symbol { font-size: 28px; font-weight: bold; color: #667eea; margin: 0 15px; vertical-align: middle; }";
    out << ".alert-danger { border-right: 6px solid #dc3545; background: #fff5f5; }";
    out << "</style>";
    out << "</head><body>";
    out << "<div class='container'>";
    
    out << "<h1 class='text-center'>📊 کتابخانه عملیات ماتریسی و برداری</h1>";
    out << "<p class='text-center text-muted mb-5'>پروژه پایان ترم - مبانی کامپیوتر و برنامه‌نویسی</p>";
    
    // ================= بخش 1: تعریف ماتریس‌ها =================
    out << "<section class='mb-5'>";
    out << "<header><h2>🔢 تعریف ماتریس‌های ورودی</h2></header>";
    
    try {
        Matrix m1(2,2);
        m1.set(0,0,1); m1.set(0,1,2);
        m1.set(1,0,3); m1.set(1,1,4);
        
        Matrix m2(2,2);
        m2.set(0,0,5); m2.set(0,1,6);
        m2.set(1,0,7); m2.set(1,1,8);
        
        out << "<div class='row'>";
        out << "<div class='col-md-6'>";
        out << "<div class='input-section matrix-card'>";
        out << "<div class='card-header'>ماتریس A</div>";
        out << "<div class='card-body'>";
        out << "<span class='dimension-badge'>📐 ابعاد: " << m1.getrows() << "×" << m1.getcoulmns() << "</span>";
        m1.printHtml(out);
        out << "</div></div></div>";
        
        out << "<div class='col-md-6'>";
        out << "<div class='input-section matrix-card'>";
        out << "<div class='card-header'>ماتریس B</div>";
        out << "<div class='card-body'>";
        out << "<span class='dimension-badge'>📐 ابعاد: " << m2.getrows() << "×" << m2.getcoulmns() << "</span>";
        m2.printHtml(out);
        out << "</div></div></div>";
        out << "</div>";
        
        // ================= عملیات ماتریسی با try-catch مجزا =================
        out << "<header class='mt-5'><h2>🧮 عملیات ماتریس‌ها</h2></header>";
        
        // جمع
        try {
            Matrix m_add = m1.add(m2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>A + B =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: " << m_add.getrows() << "×" << m_add.getcoulmns() << "</span>";
            m_add.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // تفریق
        try {
            Matrix m_minus = m1.minus(m2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>A - B =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: " << m_minus.getrows() << "×" << m_minus.getcoulmns() << "</span>";
            m_minus.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // ضرب
        try {
            Matrix m_mul = m1.multiply(m2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>A × B =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: " << m_mul.getrows() << "×" << m_mul.getcoulmns() << "</span>";
            m_mul.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // دترمینان
        try {
            double m_det = m1.determinant();
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>det(A) =</span> ";
            out << "<span style='font-size: 28px; font-weight: bold; color: #28a745;'>" << m_det << "</span>";
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // معکوس
        try {
            Matrix m_inv = m1.inverse();
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>A⁻¹ =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: " << m_inv.getrows() << "×" << m_inv.getcoulmns() << "</span>";
            m_inv.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
    } catch (const runtime_error& e) {
        printHtmlError(out, "خطا در تعریف ماتریس‌ها: " + string(e.what()));
    }
    
    // ================= بردارها =================
    out << "<section class='mb-5 mt-5'>";
    out << "<header><h2>📐 تعریف بردارهای ورودی</h2></header>";
    
    try {
        Matrix v1(1,3);
        v1.set(0,0,1); v1.set(0,1,2); v1.set(0,2,3);
        
        Matrix v2(1,3);
        v2.set(0,0,4); v2.set(0,1,5); v2.set(0,2,6);
        
        out << "<div class='row'>";
        out << "<div class='col-md-6'>";
        out << "<div class='input-section matrix-card'>";
        out << "<div class='card-header'>بردار u</div>";
        out << "<div class='card-body'>";
        out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v1.getcoulmns() << "</span>";
        v1.printHtml(out);
        out << "</div></div></div>";
        
        out << "<div class='col-md-6'>";
        out << "<div class='input-section matrix-card'>";
        out << "<div class='card-header'>بردار v</div>";
        out << "<div class='card-body'>";
        out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v2.getcoulmns() << "</span>";
        v2.printHtml(out);
        out << "</div></div></div>";
        out << "</div>";
        
        // ================= عملیات برداری =================
        out << "<header class='mt-5'><h2>⚡ عملیات بردارها</h2></header>";
        // جمع بردارها
        try {
            Matrix v_add = v1.vectoradd(v2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>u + v =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v_add.getcoulmns() << "</span>";
            v_add.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // تفریق بردارها
        try {
            Matrix v_minus = v1.vectorminus(v2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>u - v =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v_minus.getcoulmns() << "</span>";
            v_minus.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // ضرب داخلی
        try {
            double v_dot = v1.vectordot(v2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>u · v =</span> ";
            out << "<span style='font-size: 28px; font-weight: bold; color: #28a745;'>" << v_dot << "</span>";
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // ضرب خارجی
        try {
            Matrix v_cp = v1.vectorcp(v2);
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>u × v =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v_cp.getcoulmns() << "</span>";
            v_cp.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // اندازه بردار
        try {
            double v_norm = v1.vectornorm();
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>||u|| =</span> ";
            out << "<span style='font-size: 28px; font-weight: bold; color: #28a745;'>" << v_norm << "</span>";
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
        // بردار یکه
        try {
            Matrix v_unit = v1.vectorunit();
            out << "<div class='output-section'>";
            out << "<span class='math-symbol'>û =</span>";
            out << "<span class='dimension-badge'>📐 ابعاد: 1×" << v_unit.getcoulmns() << "</span>";
            v_unit.printHtml(out);
            out << "</div>";
        } catch (const runtime_error& e) {
            printHtmlError(out, e.what());
        }
        
    } catch (const runtime_error& e) {
        printHtmlError(out, "خطا در تعریف بردارها: " + string(e.what()));
    }
    
  
  
    
    out << "</section>";
    
    // ================= FOOTER =================
    out << "<footer class='mt-5 text-center text-muted'>";
    out << "<hr>";
   
    out << "<p>پروژه پایان ترم مبانی کامپیوتر - دانشگاه گیلان</p>";
    out << "</footer>";
    
    out << "</div>"; // container
    out << "<script src='https://cdn.jsdelivr.net/npm/bootstrap@5.3.2/dist/js/bootstrap.bundle.min.js'></script>";
    out << "</body></html>";
    
    out.close();
    
    cout << "✅ گزارش با موفقیت در فایل report_sample.html ایجاد شد." << endl;
    cout << "📁 فایل گزارش باز شود: report_sample.html" << endl;
    
    return 0;
}