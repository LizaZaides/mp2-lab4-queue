#pragma once
#include "../mp2-lab4-queue/Queue.h"

namespace CppWinForm1 {
	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Globalization;

	public ref class MyForm : public System::Windows::Forms::Form {
	public:
		MyForm(void) {
			InitializeComponent();
			rnd = gcnew Random();
			queuePtr = nullptr;
		}
	protected:
		~MyForm() {
			if (components) delete components;
			FreeQueue();
		}

	private:
		System::Windows::Forms::PictureBox^ pictureBox1;
		System::Windows::Forms::Button^ button1;
		System::Windows::Forms::Timer^ timer1;
		System::Windows::Forms::Label^ lblSize;
		System::Windows::Forms::TextBox^ txtSize;
		System::Windows::Forms::Label^ lblProbAdd;
		System::Windows::Forms::TextBox^ txtProbAdd;
		System::Windows::Forms::Label^ lblProbDel;
		System::Windows::Forms::TextBox^ txtProbDel;
		System::Windows::Forms::Label^ lblTicks;
		System::Windows::Forms::TextBox^ txtTicks;
		System::Windows::Forms::Label^ lblStatTick;
		System::Windows::Forms::Label^ lblStatCount;
		System::Windows::Forms::Label^ lblStatHead;
		System::Windows::Forms::Label^ lblStatTail;
		System::ComponentModel::IContainer^ components;

		void* queuePtr;
		Random^ rnd;
		int maxSize;
		int maxTicks;
		int currentTick;
		double pAdd, pDel;

		::Queue<int>* GetQueue() {
			return static_cast<::Queue<int>*>(queuePtr);
		}

		void FreeQueue() {
			if (queuePtr) {
				delete GetQueue();
				queuePtr = nullptr;
			}
		}

#pragma region Windows Form Designer generated code
		void InitializeComponent(void) {
			this->components = (gcnew System::ComponentModel::Container());
			this->pictureBox1 = (gcnew System::Windows::Forms::PictureBox());
			this->button1 = (gcnew System::Windows::Forms::Button());
			this->timer1 = (gcnew System::Windows::Forms::Timer(this->components));
			this->lblSize = (gcnew System::Windows::Forms::Label());
			this->txtSize = (gcnew System::Windows::Forms::TextBox());
			this->lblProbAdd = (gcnew System::Windows::Forms::Label());
			this->txtProbAdd = (gcnew System::Windows::Forms::TextBox());
			this->lblProbDel = (gcnew System::Windows::Forms::Label());
			this->txtProbDel = (gcnew System::Windows::Forms::TextBox());
			this->lblTicks = (gcnew System::Windows::Forms::Label());
			this->txtTicks = (gcnew System::Windows::Forms::TextBox());
			this->lblStatTick = (gcnew System::Windows::Forms::Label());
			this->lblStatCount = (gcnew System::Windows::Forms::Label());
			this->lblStatHead = (gcnew System::Windows::Forms::Label());
			this->lblStatTail = (gcnew System::Windows::Forms::Label());
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->BeginInit();
			this->SuspendLayout();
			// 
			// pictureBox1
			// 
			this->pictureBox1->BackColor = System::Drawing::SystemColors::ControlLightLight;
			this->pictureBox1->Location = System::Drawing::Point(250, 50);
			this->pictureBox1->Name = L"pictureBox1";
			this->pictureBox1->Size = System::Drawing::Size(300, 300);
			this->pictureBox1->TabIndex = 0;
			this->pictureBox1->TabStop = false;
			this->pictureBox1->Click += gcnew System::EventHandler(this, &MyForm::pictureBox1_Click);
			this->pictureBox1->Paint += gcnew System::Windows::Forms::PaintEventHandler(this, &MyForm::pictureBox1_Paint);
			// 
			// button1
			// 
			this->button1->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
			this->button1->Location = System::Drawing::Point(30, 30);
			this->button1->Name = L"button1";
			this->button1->Size = System::Drawing::Size(150, 40);
			this->button1->TabIndex = 1;
			this->button1->Text = L"Старт";
			this->button1->UseVisualStyleBackColor = true;
			this->button1->Click += gcnew System::EventHandler(this, &MyForm::button1_Click);
			// 
			// timer1
			// 
			this->timer1->Interval = 400;
			this->timer1->Tick += gcnew System::EventHandler(this, &MyForm::timer1_Tick);
			// 
			// lblSize
			// 
			this->lblSize->AutoSize = true;
			this->lblSize->Location = System::Drawing::Point(30, 90);
			this->lblSize->Name = L"lblSize";
			this->lblSize->Size = System::Drawing::Size(93, 13);
			this->lblSize->TabIndex = 11;
			this->lblSize->Text = L"Размер очереди:";
			// 
			// txtSize
			// 
			this->txtSize->Location = System::Drawing::Point(160, 87);
			this->txtSize->Name = L"txtSize";
			this->txtSize->Size = System::Drawing::Size(60, 20);
			this->txtSize->TabIndex = 10;
			// 
			// lblProbAdd
			// 
			this->lblProbAdd->AutoSize = true;
			this->lblProbAdd->Location = System::Drawing::Point(30, 130);
			this->lblProbAdd->Name = L"lblProbAdd";
			this->lblProbAdd->Size = System::Drawing::Size(128, 13);
			this->lblProbAdd->TabIndex = 9;
			this->lblProbAdd->Text = L"Шанс поступления [0-1]:";
			// 
			// txtProbAdd
			// 
			this->txtProbAdd->Location = System::Drawing::Point(160, 127);
			this->txtProbAdd->Name = L"txtProbAdd";
			this->txtProbAdd->Size = System::Drawing::Size(60, 20);
			this->txtProbAdd->TabIndex = 8;
			// 
			// lblProbDel
			// 
			this->lblProbDel->AutoSize = true;
			this->lblProbDel->Location = System::Drawing::Point(30, 170);
			this->lblProbDel->Name = L"lblProbDel";
			this->lblProbDel->Size = System::Drawing::Size(111, 13);
			this->lblProbDel->TabIndex = 7;
			this->lblProbDel->Text = L"Шанс удаления [0-1]:";
			// 
			// txtProbDel
			// 
			this->txtProbDel->Location = System::Drawing::Point(160, 167);
			this->txtProbDel->Name = L"txtProbDel";
			this->txtProbDel->Size = System::Drawing::Size(60, 20);
			this->txtProbDel->TabIndex = 6;
			// 
			// lblTicks
			// 
			this->lblTicks->AutoSize = true;
			this->lblTicks->Location = System::Drawing::Point(30, 210);
			this->lblTicks->Name = L"lblTicks";
			this->lblTicks->Size = System::Drawing::Size(106, 13);
			this->lblTicks->TabIndex = 5;
			this->lblTicks->Text = L"Количество тактов:";
			// 
			// txtTicks
			// 
			this->txtTicks->Location = System::Drawing::Point(160, 207);
			this->txtTicks->Name = L"txtTicks";
			this->txtTicks->Size = System::Drawing::Size(60, 20);
			this->txtTicks->TabIndex = 4;
			// 
			// lblStatTick
			// 
			this->lblStatTick->AutoSize = true;
			this->lblStatTick->Location = System::Drawing::Point(600, 50);
			this->lblStatTick->Name = L"lblStatTick";
			this->lblStatTick->Size = System::Drawing::Size(60, 13);
			this->lblStatTick->TabIndex = 3;
			this->lblStatTick->Text = L"Такт: 0 / 0";
			// 
			// lblStatCount
			// 
			this->lblStatCount->AutoSize = true;
			this->lblStatCount->Location = System::Drawing::Point(600, 80);
			this->lblStatCount->Name = L"lblStatCount";
			this->lblStatCount->Size = System::Drawing::Size(92, 13);
			this->lblStatCount->TabIndex = 2;
			this->lblStatCount->Text = L"Элементов: 0 / 0";
			// 
			// lblStatHead
			// 
			this->lblStatHead->AutoSize = true;
			this->lblStatHead->Location = System::Drawing::Point(600, 110);
			this->lblStatHead->Name = L"lblStatHead";
			this->lblStatHead->Size = System::Drawing::Size(83, 13);
			this->lblStatHead->TabIndex = 1;
			this->lblStatHead->Text = L"Индекс Head: -";
			// 
			// lblStatTail
			// 
			this->lblStatTail->AutoSize = true;
			this->lblStatTail->Location = System::Drawing::Point(600, 140);
			this->lblStatTail->Name = L"lblStatTail";
			this->lblStatTail->Size = System::Drawing::Size(74, 13);
			this->lblStatTail->TabIndex = 0;
			this->lblStatTail->Text = L"Индекс Tail: -";
			// 
			// MyForm
			// 
			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->ClientSize = System::Drawing::Size(800, 400);
			this->Controls->Add(this->lblStatTail);
			this->Controls->Add(this->lblStatHead);
			this->Controls->Add(this->lblStatCount);
			this->Controls->Add(this->lblStatTick);
			this->Controls->Add(this->txtTicks);
			this->Controls->Add(this->lblTicks);
			this->Controls->Add(this->txtProbDel);
			this->Controls->Add(this->lblProbDel);
			this->Controls->Add(this->txtProbAdd);
			this->Controls->Add(this->lblProbAdd);
			this->Controls->Add(this->txtSize);
			this->Controls->Add(this->lblSize);
			this->Controls->Add(this->button1);
			this->Controls->Add(this->pictureBox1);
			this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
			this->MaximizeBox = false;
			this->Name = L"MyForm";
			this->Text = L"Лабораторная работа №4";
			this->Load += gcnew System::EventHandler(this, &MyForm::MyForm_Load);
			(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->pictureBox1))->EndInit();
			this->ResumeLayout(false);
			this->PerformLayout();

		}
#pragma endregion

	private: System::Void button1_Click(System::Object^ sender, System::EventArgs^ e) {
		try {
			maxSize = Convert::ToInt32(txtSize->Text);
			maxTicks = Convert::ToInt32(txtTicks->Text);
			String^ sAdd = txtProbAdd->Text->Replace(',', '.');
			String^ sDel = txtProbDel->Text->Replace(',', '.');
			pAdd = Double::Parse(sAdd, CultureInfo::InvariantCulture);
			pDel = Double::Parse(sDel, CultureInfo::InvariantCulture);
			if (maxSize <= 0 || maxTicks <= 0)
				throw gcnew Exception(L"Размер и такты должны быть больше 0");
			if (pAdd < 0 || pAdd > 1 || pDel < 0 || pDel > 1)
				throw gcnew Exception(L"Вероятность должна быть от 0 до 1");
			FreeQueue();
			queuePtr = new ::Queue<int>(maxSize);
			currentTick = 0;
			timer1->Start();
		}
		catch (Exception^ ex) {
			MessageBox::Show(L"Ошибка ввода:\n" + ex->Message, L"Внимание",
				MessageBoxButtons::OK, MessageBoxIcon::Warning);
		}
	}

	private: System::Void timer1_Tick(System::Object^ sender, System::EventArgs^ e) {
		auto* q = GetQueue();
		if (!q || currentTick >= maxTicks) {
			timer1->Stop();
			return;
		}
		currentTick++;
		if (!q->IsEmpty() && rnd->NextDouble() < pDel) {
			q->pop();
		}
		if (!q->IsFull() && rnd->NextDouble() < pAdd) {
			q->push(1 + rnd->Next(99));
		}
		lblStatTick->Text = L"Такт: " + currentTick + L" / " + maxTicks;
		lblStatCount->Text = L"Элементов: " + q->GetSize() + L" / " + maxSize;
		lblStatHead->Text = L"Индекс Head: " + q->GetHeadInd();
		lblStatTail->Text = L"Индекс Tail: " + q->GetTailInd();
		pictureBox1->Invalidate();
	}

	private: System::Void pictureBox1_Paint(System::Object^ sender, System::Windows::Forms::PaintEventArgs^ e) {
		auto* q = GetQueue();
		if (!q || maxSize <= 0) return;
		Graphics^ g = e->Graphics;
		g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
		int w = pictureBox1->Width;
		int h = pictureBox1->Height;
		int cx = w / 2;
		int cy = h / 2;
		int rad = Math::Min(w, h) / 2 - 20;
		int innerR = rad / 2;
		float angleStep = 360.0f / maxSize;
		Pen^ borderPen = gcnew Pen(Color::MidnightBlue, 2.0f);
		System::Drawing::Rectangle rect(cx - rad, cy - rad, rad * 2, rad * 2);

		int size = q->GetSize();
		int head = q->GetHeadInd();
		int tail = q->GetTailInd();

		for (int i = 0; i < maxSize; i++) {
			float startAngle = -90.0f + (i * angleStep);
			bool occupied;
			if (size == 0) {
				occupied = false;
			}
			else if (tail >= head) {
				occupied = (i >= head && i <= tail);
			}
			else {
				occupied = (i >= head || i <= tail);
			}

			Brush^ brush = occupied ? Brushes::HotPink : Brushes::White;
			g->FillPie(brush, rect, startAngle, angleStep);
			g->DrawPie(borderPen, rect, startAngle, angleStep);
		}
		g->FillEllipse(Brushes::White, cx - innerR, cy - innerR, innerR * 2, innerR * 2);
		g->DrawEllipse(borderPen, cx - innerR, cy - innerR, innerR * 2, innerR * 2);
	}
	private: System::Void MyForm_Load(System::Object^ sender, System::EventArgs^ e) {
	}
	private: System::Void pictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
	}
};
}