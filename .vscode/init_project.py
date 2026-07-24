# ====================================================================
# 📌 【init_project.py 手动修改汇总表 (****)】
# 当升级软件时，此脚本仅需在 Section 4 手动修改 3 处基础头文件路径：
# 1. "C:/ti/mspm0_sdk_2_10_00_04/source" -> 升级 SDK 时修改版本号
# 2. "C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include" -> 升级 SDK 时修改版本号
# 3. "D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/include" -> 升级编译器时修改版本号
# ====================================================================

import os
import glob
import re
import json

# ==========================================
# 自动识别并将工作目录切换到工程根目录（上一级目录）
# ==========================================
script_dir = os.path.dirname(os.path.abspath(__file__))
project_root = os.path.dirname(script_dir)
os.chdir(project_root)

# 确保切换成功
if not os.path.exists("main.c") and not os.path.exists(".vscode"):
    print("【错误】未在当前目录的上一级找到工程根目录！")
    input("按回车键退出...")
    exit()

print("===== 开始智能配置工程 =====")

# 1. 自动检测编译输出目录是 Debug 还是 Release
# ----- [自动识别] 自动检测并刷新任务中的 Debug 或 Release 编译目录
build_dir = "Debug"
if os.path.exists("Release") and not os.path.exists("Debug"):
    build_dir = "Release"
print(f"  [✓] 编译输出目录检测为: {build_dir}")

# 2. 自动扫描当前工程的物理文件名
# ----- [自动识别] 自动扫描工程特有文件名 (.syscfg / .ccxml / .out)
syscfg_files = glob.glob("*.syscfg")
syscfg_name = syscfg_files[0] if syscfg_files else None

ccxml_files = glob.glob("targetConfigs/*.ccxml")
ccxml_name = os.path.basename(ccxml_files[0]) if ccxml_files else None

out_files = glob.glob(f"{build_dir}/*.out")
out_name = os.path.basename(out_files[0]) if out_files else None

# 打印扫描到的物理文件
if syscfg_name: print(f"  [✓] 检测到 SysConfig 配置: {syscfg_name}")
else: print("  [!] 未找到 .syscfg 文件")

if ccxml_name: print(f"  [✓] 检测到仿真器配置: {ccxml_name}")
else: print("  [!] 未找到 .ccxml 文件")

if out_name: print(f"  [✓] 检测到固件文件: {out_name}")
else: print("  [!] 未在 {build_dir} 文件夹下找到 .out 固件，请先在 CCS 中编译一次！")

# 3. 自动更新 tasks.json (保留所有中文注释)
tasks_path = os.path.join(".vscode", "tasks.json")
if os.path.exists(tasks_path):
    with open(tasks_path, "r", encoding="utf-8") as f:
        content = f.read()

    # 替换编译输出路径为 Debug 或 Release
    content = re.sub(
        r'"\$\{workspaceFolder\}/(Debug|Release)"',
        f'"${{workspaceFolder}}/{build_dir}"',
        content
    )

    # 替换仿真器配置文件名 (.ccxml)
    if ccxml_name:
        content = re.sub(
            r'"\$\{workspaceFolder\}/targetConfigs/[^"]+\.ccxml"',
            f'"${{workspaceFolder}}/targetConfigs/{ccxml_name}"',
            content
        )
    
    # 替换固件路径及文件名 (.out)
    if out_name:
        content = re.sub(
            r'"\$\{workspaceFolder\}/(Debug|Release)/[^"]+\.out"',
            f'"${{workspaceFolder}}/{build_dir}/{out_name}"',
            content
        )
        
    # 替换 SysConfig 配置文件名 (.syscfg)
    if syscfg_name:
        content = re.sub(
            r'"\$\{workspaceFolder\}/[^"/]+\.syscfg"',
            f'"${{workspaceFolder}}/{syscfg_name}"',
            content
        )

    with open(tasks_path, "w", encoding="utf-8") as f:
        f.write(content)
    # ----------------------------------------------------------------
    # 【已按要求修改输出提示】
    # ----------------------------------------------------------------
    print("  [✓] tasks.json 文件修改成功！")
else:
    print("  [×] 未找到 tasks.json，请检查 .vscode 文件夹是否存在。")

# 4. 自动扫描本地文件夹并更新 c_cpp_properties.json
properties_path = os.path.join(".vscode", "c_cpp_properties.json")
if os.path.exists(properties_path):
    # 自动检测芯片型号并更新宏定义 (Define)
    mcu_name = "MSPM0G3507"  # 默认备用值
    
    # 从 .ccxml 文件名中提取芯片型号
    if ccxml_name:
        mcu_match = re.search(r'(MSPM0[GL]\d+)', ccxml_name, re.IGNORECASE)
        if mcu_match:
            mcu_name = mcu_match.group(1).upper()
    # 若失败，尝试读取 .syscfg 文件内容匹配芯片型号
    elif syscfg_name and os.path.exists(syscfg_name):
        with open(syscfg_name, "r", encoding="utf-8") as f:
            syscfg_content = f.read()
        mcu_match = re.search(r'(MSPM0[GL]\d+)', syscfg_content, re.IGNORECASE)
        if mcu_match:
            mcu_name = mcu_match.group(1).upper()
            
    print(f"  [✓] 自动识别芯片型号为: {mcu_name}")
    define_macro = f"__{mcu_name}__"

    # 头文件基础路径
    # **** [手动修改] 以下 3 个路径，当你在电脑上升级了 SDK 或编译器时，需手动在此修改版本号
    base_includes = [
        "C:/ti/mspm0_sdk_2_10_00_04/source",                             # **** [手动修改] 升级 SDK 需修改此处
        "C:/ti/mspm0_sdk_2_10_00_04/source/third_party/CMSIS/Core/Include", # **** [手动修改] 升级 SDK 需修改此处
        "D:/CCS/ccs/tools/compiler/ti-cgt-armllvm_4.0.4.LTS/include"     # **** [手动修改] 升级编译器需修改此处
    ]
    
    # 默认包含编译输出路径 (SysConfig 生成的头文件在这里)
    local_includes = [
        "${workspaceFolder}",
        f"${{workspaceFolder}}/{build_dir}"
    ]
    
    # 扫描自定义文件夹 (排除 IDE 默认生成的垃圾文件夹)
    exclude_dirs = {".settings", ".theia", ".vscode", "targetConfigs", "Debug", "Release", ".git"}
    for root, dirs, files in os.walk("."):
        dirs[:] = [d for d in dirs if d not in exclude_dirs]
        
        # 核心判断逻辑：如果文件夹名字叫 "Inc" (不区分大小写)，或者该文件夹下含有 .h 文件
        folder_name = os.path.basename(root)
        has_h_files = any(f.endswith(".h") for f in files)
        
        if folder_name.lower() == "inc" or has_h_files:
            rel_path = os.path.relpath(root, ".").replace("\\", "/")
            if rel_path != ".":
                local_includes.append(f"${{workspaceFolder}}/{rel_path}")
                print(f"  [+] 自动识别自定义头文件目录: {rel_path}")

    full_includes = base_includes + local_includes

    try:
        with open(properties_path, "r", encoding="utf-8") as f:
            config = json.load(f)
            
        # 自动写入最新的包含路径
        config["configurations"][0]["includePath"] = full_includes
        # 自动写入识别出的芯片宏定义（例如 ["__MSPM0G3507__"]）
        config["configurations"][0]["defines"] = [define_macro]
        
        with open(properties_path, "w", encoding="utf-8") as f:
            json.dump(config, f, indent=4, ensure_ascii=False)
        print("  [✓] c_cpp_properties.json 头文件和芯片宏定义刷新成功！")
    except Exception as e:
        print(f"  [×] 更新 c_cpp_properties.json 失败: {e}")

print("===== 初始化完成！ =====")