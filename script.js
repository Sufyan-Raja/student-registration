const students = [];
const $ = (id) => document.getElementById(id);

function gradeFor(marks) {
  if (marks >= 90) return "A+";
  if (marks >= 80) return "A";
  if (marks >= 70) return "B";
  if (marks >= 60) return "C";
  if (marks >= 50) return "D";
  return "F";
}

function render() {
  $("studentRows").innerHTML = students.map((s, i) => {
    const grade = gradeFor(s.marks);
    const cls = s.marks >= 80 ? "good" : (s.marks < 50 ? "low" : "");
    return `<tr><td>${i + 1}</td><td>${escapeHtml(s.name)}</td><td>${escapeHtml(s.id)}</td><td>${escapeHtml(s.department)}</td><td>${s.marks}</td><td><span class="grade ${cls}">${grade}</span></td></tr>`;
  }).join("");

  $("totalCount").textContent = students.length;
  $("passCount").textContent = students.filter(s => s.marks >= 50).length;
  const best = students.reduce((a, b) => !a || b.marks > a.marks ? b : a, null);
  $("topName").textContent = best ? best.name : "—";
  $("highest").textContent = best ? `${best.marks.toFixed(2)}%` : "0%";
  $("bestStudent").textContent = best ? best.name : "—";
  $("bestDetails").textContent = best ? `${best.id} • ${best.marks}% • ${gradeFor(best.marks)} Grade` : "Add a student to see results.";

  const counts = {"A+":0,A:0,B:0,C:0,D:0,F:0};
  students.forEach(s => counts[gradeFor(s.marks)]++);
  $("gradeSummary").textContent = students.length
    ? Object.entries(counts).map(([g,n]) => `${g}: ${n} student(s)`).join("   |   ")
    : "No student records yet.";
}

function escapeHtml(value) {
  return String(value).replace(/[&<>"']/g, ch => ({"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[ch]));
}

$("studentForm").addEventListener("submit", (event) => {
  event.preventDefault();
  const name = $("name").value.trim();
  const id = $("studentId").value.trim();
  const department = $("department").value.trim();
  const marks = Number($("marks").value);

  if (!name || !id || !department || !Number.isFinite(marks) || marks < 0 || marks > 100) {
    $("message").textContent = "Please enter valid information. Marks must be from 0 to 100.";
    return;
  }
  if (students.some(s => s.id.toLowerCase() === id.toLowerCase())) {
    $("message").textContent = "That student ID already exists.";
    return;
  }
  students.push({name, id, department, marks});
  $("studentForm").reset();
  $("message").textContent = "Student added to this browser preview.";
  render();
});

$("searchBtn").addEventListener("click", () => {
  const id = $("search").value.trim().toLowerCase();
  const found = students.find(s => s.id.toLowerCase() === id);
  $("message").textContent = found
    ? `Found: ${found.name}, ${found.department}, ${found.marks} marks, grade ${gradeFor(found.marks)}.`
    : "No matching student found in this browser preview.";
});

$("resetDemo").addEventListener("click", () => {
  students.length = 0;
  $("message").textContent = "Browser preview records cleared.";
  render();
});

render();
