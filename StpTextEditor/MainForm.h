#pragma once

using namespace System;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::IO;
using namespace System::Text;
using namespace System::Windows::Forms;

namespace StpTextEditor
{
    public ref class MainForm : public Form
    {
    private:
        // Student details shown in the About message box.
        literal String^ StudentName = "De klerk Nyamnde Tendoh";
        literal String^ StudentGroup = "PIT";

        TextBox^ editor;
        Panel^ header;
        ToolStripStatusLabel^ statusLabel;
        OpenFileDialog^ openDialog;
        SaveFileDialog^ saveDialog;
        ColorDialog^ colorDialog;

        String^ currentPath;
        bool modified;
        bool loading;

    public:
        MainForm()
        {
            currentPath = nullptr;
            modified = false;
            loading = false;
            InitializeComponent();
            UpdateTitle();
        }

    protected:
        ~MainForm()
        {
            delete openDialog;
            delete saveDialog;
            delete colorDialog;
        }

    private:
        void InitializeComponent()
        {
            SuspendLayout();

            Text = "STP Text Editor";
            ClientSize = Drawing::Size(800, 560);
            MinimumSize = Drawing::Size(600, 400);
            StartPosition = FormStartPosition::CenterScreen;
            BackColor = Color::FromArgb(228, 238, 246);
            Font = gcnew Drawing::Font("Segoe UI", 10.0f);
            AutoScaleMode = System::Windows::Forms::AutoScaleMode::Dpi;

            openDialog = gcnew OpenFileDialog();
            openDialog->Title = "Open STP text file";
            openDialog->Filter = "STP text files (*.stp)|*.stp";
            openDialog->DefaultExt = "stp";
            openDialog->CheckFileExists = true;
            openDialog->RestoreDirectory = true;

            saveDialog = gcnew SaveFileDialog();
            saveDialog->Title = "Save STP text file";
            saveDialog->Filter = "STP text files (*.stp)|*.stp";
            saveDialog->DefaultExt = "stp";
            saveDialog->AddExtension = true;
            saveDialog->OverwritePrompt = true;
            saveDialog->CheckPathExists = true;
            saveDialog->RestoreDirectory = true;

            colorDialog = gcnew ColorDialog();
            colorDialog->FullOpen = true;

            // Menu bar: file commands, appearance command and About.
            MenuStrip^ menu = gcnew MenuStrip();
            ToolStripMenuItem^ fileMenu = gcnew ToolStripMenuItem("&File");
            ToolStripMenuItem^ openItem = gcnew ToolStripMenuItem("&Open");
            openItem->ShortcutKeys = Keys::Control | Keys::O;
            openItem->Click += gcnew EventHandler(this, &MainForm::OnOpen);
            ToolStripMenuItem^ saveItem = gcnew ToolStripMenuItem("&Save");
            saveItem->ShortcutKeys = Keys::Control | Keys::S;
            saveItem->Click += gcnew EventHandler(this, &MainForm::OnSave);
            ToolStripMenuItem^ saveAsItem = gcnew ToolStripMenuItem("Save &As...");
            saveAsItem->ShortcutKeys = Keys::Control | Keys::Shift | Keys::S;
            saveAsItem->Click += gcnew EventHandler(this, &MainForm::OnSaveAs);
            ToolStripMenuItem^ closeItem = gcnew ToolStripMenuItem("&Close");
            closeItem->Click += gcnew EventHandler(this, &MainForm::OnClose);
            fileMenu->DropDownItems->Add(openItem);
            fileMenu->DropDownItems->Add(saveItem);
            fileMenu->DropDownItems->Add(saveAsItem);
            fileMenu->DropDownItems->Add(gcnew ToolStripSeparator());
            fileMenu->DropDownItems->Add(closeItem);

            ToolStripMenuItem^ appearanceMenu = gcnew ToolStripMenuItem("&Appearance");
            ToolStripMenuItem^ backgroundItem = gcnew ToolStripMenuItem("&Background colour...");
            backgroundItem->Click += gcnew EventHandler(this, &MainForm::OnBackground);
            appearanceMenu->DropDownItems->Add(backgroundItem);

            ToolStripMenuItem^ aboutItem = gcnew ToolStripMenuItem("&About");
            aboutItem->Click += gcnew EventHandler(this, &MainForm::OnAbout);
            menu->Items->Add(fileMenu);
            menu->Items->Add(appearanceMenu);
            menu->Items->Add(aboutItem);
            MainMenuStrip = menu;
            Controls->Add(menu);

            header = gcnew Panel();
            header->Location = Point(16, 40);
            header->Size = Drawing::Size(768, 94);
            header->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            header->BackColor = Color::Transparent;
            header->Paint += gcnew PaintEventHandler(this, &MainForm::DrawDecorations);
            header->Resize += gcnew EventHandler(this, &MainForm::OnHeaderResize);
            Controls->Add(header);

            Button^ openButton = gcnew Button();
            openButton->Text = "Open";
            openButton->Location = Point(16, 150);
            openButton->Size = Drawing::Size(116, 35);
            openButton->Click += gcnew EventHandler(this, &MainForm::OnOpen);
            Controls->Add(openButton);

            Button^ saveAsButton = gcnew Button();
            saveAsButton->Text = "Save As...";
            saveAsButton->Location = Point(144, 150);
            saveAsButton->Size = Drawing::Size(116, 35);
            saveAsButton->Click += gcnew EventHandler(this, &MainForm::OnSaveAs);
            Controls->Add(saveAsButton);

            editor = gcnew TextBox();
            editor->Location = Point(16, 201);
            editor->Size = Drawing::Size(768, 315);
            editor->Anchor = AnchorStyles::Top | AnchorStyles::Bottom |
                AnchorStyles::Left | AnchorStyles::Right;
            editor->Multiline = true;
            editor->AcceptsReturn = true;
            editor->AcceptsTab = true;
            editor->ScrollBars = System::Windows::Forms::ScrollBars::Both;
            editor->WordWrap = false;
            editor->MaxLength = 0;
            editor->Font = gcnew Drawing::Font("Consolas", 11.0f);
            editor->TextChanged += gcnew EventHandler(this, &MainForm::OnTextChanged);
            Controls->Add(editor);

            StatusStrip^ status = gcnew StatusStrip();
            statusLabel = gcnew ToolStripStatusLabel();
            statusLabel->Spring = true;
            statusLabel->TextAlign = ContentAlignment::MiddleLeft;
            status->Items->Add(statusLabel);
            Controls->Add(status);

            FormClosing += gcnew FormClosingEventHandler(this, &MainForm::OnFormClosing);
            ActiveControl = editor;
            ResumeLayout(false);
            PerformLayout();
        }

        // Draw four different primitives using the GDI+ Graphics class.
        // Painting in the Paint event ensures they survive resizing/repainting.
        void DrawDecorations(Object^ sender, PaintEventArgs^ e)
        {
            Graphics^ g = e->Graphics;
            g->SmoothingMode = SmoothingMode::AntiAlias;

            Color background = BackColor;
            Color ink = background.GetBrightness() < 0.48f ? Color::White : Color::FromArgb(20, 45, 70);
            SolidBrush^ textBrush = gcnew SolidBrush(ink);
            Drawing::Font^ heading = gcnew Drawing::Font("Segoe UI", 20.0f, FontStyle::Bold);
            Drawing::Font^ subtitle = gcnew Drawing::Font("Segoe UI", 10.0f);
            Pen^ linePen = gcnew Pen(ink, 2.0f);
            SolidBrush^ blue = gcnew SolidBrush(Color::FromArgb(51, 125, 185));
            SolidBrush^ teal = gcnew SolidBrush(Color::FromArgb(0, 153, 143));
            SolidBrush^ gold = gcnew SolidBrush(Color::FromArgb(246, 178, 59));

            try
            {
                g->DrawString("STP Text Editor", heading, textBrush, 0.0f, 4.0f);
                g->DrawString("Create, open and save plain-text .stp documents", subtitle, textBrush, 1.0f, 44.0f);

                int x = header->ClientSize.Width - 155;
                // 1. Line
                g->DrawLine(linePen, 2, 85, header->ClientSize.Width - 2, 85);
                // 2. Rectangle
                g->FillRectangle(blue, x, 12, 39, 39);
                g->DrawRectangle(linePen, x, 12, 39, 39);
                // 3. Ellipse
                g->FillEllipse(teal, x + 53, 12, 39, 39);
                g->DrawEllipse(linePen, x + 53, 12, 39, 39);
                // 4. Polygon (triangle)
                array<Point>^ triangle = gcnew array<Point> {
                    Point(x + 126, 10), Point(x + 102, 52), Point(x + 150, 52)
                };
                g->FillPolygon(gold, triangle);
                g->DrawPolygon(linePen, triangle);
            }
            finally
            {
                delete textBrush;
                delete heading;
                delete subtitle;
                delete linePen;
                delete blue;
                delete teal;
                delete gold;
            }
        }

        void OnHeaderResize(Object^ sender, EventArgs^ e)
        {
            header->Invalidate();
        }

        void UpdateTitle()
        {
            String^ name = String::IsNullOrEmpty(currentPath)
                ? "Untitled.stp" : Path::GetFileName(currentPath);
            Text = (modified ? "* " : "") + name + " - STP Text Editor";
            statusLabel->Text = name + (modified ? "  |  Unsaved changes" : "  |  Ready") +
                "  |  " + Convert::ToString(editor->TextLength) + " characters";
        }

        void OnTextChanged(Object^ sender, EventArgs^ e)
        {
            if (!loading && statusLabel != nullptr)
            {
                modified = true;
                UpdateTitle();
            }
        }

        void ShowError(String^ action, Exception^ ex)
        {
            MessageBox::Show(this, action + ":\n" + ex->Message,
                "STP Text Editor", MessageBoxButtons::OK, MessageBoxIcon::Error);
        }

        bool WriteFile(String^ path)
        {
            try
            {
                File::WriteAllText(path, editor->Text, gcnew UTF8Encoding(false));
                currentPath = path;
                modified = false;
                UpdateTitle();
                return true;
            }
            catch (Exception^ ex)
            {
                ShowError("Unable to save the file", ex);
                return false;
            }
        }

        bool SaveAs()
        {
            saveDialog->FileName = String::IsNullOrEmpty(currentPath)
                ? "Untitled.stp" : Path::GetFileName(currentPath);

            while (saveDialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
            {
                if (String::Equals(Path::GetExtension(saveDialog->FileName), ".stp",
                    StringComparison::OrdinalIgnoreCase))
                {
                    return WriteFile(saveDialog->FileName);
                }

                MessageBox::Show(this, "Please use the .stp file extension.",
                    "Invalid filename", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                saveDialog->FileName = Path::ChangeExtension(saveDialog->FileName, ".stp");
            }
            return false; // Cancel
        }

        bool SaveCurrent()
        {
            return String::IsNullOrEmpty(currentPath) ? SaveAs() : WriteFile(currentPath);
        }

        bool ConfirmDiscardOrSave()
        {
            if (!modified)
                return true;

            System::Windows::Forms::DialogResult answer = MessageBox::Show(this,
                "Save your changes before continuing?", "Unsaved changes",
                MessageBoxButtons::YesNoCancel, MessageBoxIcon::Question);

            if (answer == System::Windows::Forms::DialogResult::Yes)
                return SaveCurrent();
            return answer == System::Windows::Forms::DialogResult::No;
        }

        void OnOpen(Object^ sender, EventArgs^ e)
        {
            if (openDialog->ShowDialog(this) != System::Windows::Forms::DialogResult::OK)
                return;
            if (!ConfirmDiscardOrSave())
                return;

            try
            {
                String^ contents = File::ReadAllText(openDialog->FileName, Encoding::UTF8);
                loading = true;
                try
                {
                    editor->Text = contents;
                    currentPath = openDialog->FileName;
                    modified = false;
                }
                finally
                {
                    loading = false;
                }
                UpdateTitle();
                editor->Focus();
            }
            catch (Exception^ ex)
            {
                ShowError("Unable to open the file", ex);
            }
        }

        void OnSave(Object^ sender, EventArgs^ e)
        {
            SaveCurrent();
        }

        void OnSaveAs(Object^ sender, EventArgs^ e)
        {
            SaveAs();
        }

        void OnBackground(Object^ sender, EventArgs^ e)
        {
            colorDialog->Color = BackColor;
            if (colorDialog->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
            {
                BackColor = colorDialog->Color;
                header->Invalidate();
            }
        }

        void OnClose(Object^ sender, EventArgs^ e)
        {
            Close();
        }

        void OnFormClosing(Object^ sender, FormClosingEventArgs^ e)
        {
            if (!ConfirmDiscardOrSave())
                e->Cancel = true;
        }

        void OnAbout(Object^ sender, EventArgs^ e)
        {
            MessageBox::Show(this,
                "STP Text Editor\n"
                "Author: " + StudentName + "\n"
                "Group: " + StudentGroup + "\n\n"
                "Project: C++/CLI Windows Forms application for creating, "
                "opening and saving plain-text .stp files. Includes a colour "
                "picker and four GDI+ graphics primitives.",
                "About STP Text Editor", MessageBoxButtons::OK,
                MessageBoxIcon::Information);
        }
    };
}
