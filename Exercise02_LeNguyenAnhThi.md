**Exercise_02**

**So sánh kiến trúc CISC và RISC**

**1.1 Khái niệm cơ bản về CISC (Complex Instruction Set Computer) và**

**RISC (Reduced Instruction Set Computer).**

\+ CISC: là kiểu kiến trúc máy tính có các instruction phức tạp, mỗi
instruction có thể thực hiện nhiều tác vụ trong một lần thực thi.

\+ RISC: Là kiểu kiến trúc sử dụng các instruction đơn giản nhưng số
lượng cá tập lệnh sẽ nhiều, mỗi instruction thường thì thực hiện một tác
vụ nhỏ đơn giản.

**1.2. Trình bày ưu điểm và nhược điểm của từng loại kiến trúc.**\
**CISC (Complex Instruction Set Computer)**

-   **Ưu điểm:**

\+ Số lượng instruction ít.

\+ Chương trình assembly ngắn gọn.

\+ Tiết kiệm bộ nhớ.

\+ Thuận tiện cho các chương trình phức tạp.

\+ Hỗ trợ nhiều addressing mode.

-   **Nhược điểm:**

\+ Yêu cầu phần cứng CPU phức tạp.

\+ Tiêu thụ điện năng cao.

\+ Instruction có thời gian thực thi không đồng đều.

\+ Khó tối ưu pipeline.

**RISC (Reduced Instruction Set Computer)**

-   **Ưu điểm:**

\+ Instruction đơn giản, thực thi nhanh.

\+ Dễ dàng thiết kế pipeline.

\+ Yêu cầu phần cứng đơn giản, tiết kiệm năng lượng.

-   **Nhược điểm:**

\+ Cần nhiều instruction hơn để hoàn thành tác vụ.

\+ Kích thước chương trình lớn.

\+ Assembly sẽ phức tạp hơn.

**1.3. So sánh CISC và RISC theo các tiêu chí:**

**1.3.1. Cấu trúc tập lệnh**

**CISC (Complex Instruction Set Computer)**

\+ Tập lệnh phức tạp.

\+ Độ dài instruction không cố định.

\+ Addressing mode nhiều.

**RISC (Reduced Instruction Set Computer)**

\+ Tập lệnh đơn giản.

\+ Độ dài instruction thường cố định.

\+ Addressing mode ít hơn.

**1.3.2. Tốc độ xử lý**

**CISC (Complex Instruction Set Computer)**

\+ Một instruction thực hiện nhiều việc.

\+ Nhưng decode phức tạp.

\+ Pipeline khó tối ưu.

**RISC (Reduced Instruction Set Computer)**

\+ Instruction đơn giản.

\+ Dễ pipeline.

\+ Xử lý nhanh và ổn định hơn.

**1.3.3. Kích thước chương trình**

**CISC (Complex Instruction Set Computer)**

\+ Ít instruction hơn.

\+ Chương trình ngắn hơn.

**RISC (Reduced Instruction Set Computer)**

\+ Cần nhiều instruction.

\+ Chương trình thường lớn hơn.

**1.3.4. Độ phức tạp phần cứng**

**CISC (Complex Instruction Set Computer)**

\+ Hardware phức tạp.

\+ Decoder lớn.

\+ Control unit phức tạp.

\+ Có thể dùng microcode.

**RISC (Reduced Instruction Set Computer)**

\+ Hardware đơn giản hơn.

\+ Thiết kế dễ tối ưu.

\+ Dễ tăng xung nhịp và pipeline.

**1.3.5. Ứng dụng thực tế**

CISC: Intel x86, Advanced Micro Devices Ryzen...

RISC: Arm Holdings Cortex-M, Cortex-A, RISC-V, Xtensa...

**1.4. Nêu quan điểm cá nhân: Trong bối cảnh phát triển hệ thống nhúng
hiện**

**nay, kiến trúc nào phù hợp hơn? Vì sao?**

Trong bối cảnh hiện tại, em nghĩ kiến trúc RISC sẽ phù hợp cho việc phát
triển hệ thống nhúng hơn. Vì RISC sử dụng các instruction đơn giản, dẫn
đến phần cứng CPU sẽ có thể được thiết kế gọn hơn, dễ tối ưu pipeline từ
đó xử lý các tác vụ nhanh hơn. Với yêu cầu tiết kiệm năng lượng cho các
chip nhúng thì kiến trúc RISC sẽ rất phù hợp.
