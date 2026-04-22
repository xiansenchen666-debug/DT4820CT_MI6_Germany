import pandas as pd
import PyPDF2
import os

excel_file = "DT3610CT-LQ-10_产品需求明细表10S4P _260408.xlsx"
pdf_file = "DT3610CT-LQ-10_(力神电芯)产品技术规格书_X0_260408.pdf"

print("--- EXCEL DATA ---")
try:
    xls = pd.ExcelFile(excel_file)
    for sheet in xls.sheet_names:
        print(f"\nSheet: {sheet}")
        df = pd.read_excel(xls, sheet_name=sheet)
        # Drop completely empty rows and columns to save space
        df.dropna(how='all', inplace=True)
        df.dropna(how='all', axis=1, inplace=True)
        print(df.to_csv(index=False))
except Exception as e:
    print("Error reading Excel:", e)

print("\n--- PDF DATA ---")
try:
    with open(pdf_file, "rb") as f:
        reader = PyPDF2.PdfReader(f)
        for i in range(len(reader.pages)):
            page = reader.pages[i]
            text = page.extract_text()
            if text:
                print(f"--- Page {i+1} ---")
                print(text)
except Exception as e:
    print("Error reading PDF:", e)
