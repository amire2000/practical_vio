function bindQuizzes() {
  document.querySelectorAll(".quiz:not([data-quiz-bound])").forEach((quiz) => {
    quiz.dataset.quizBound = "true";
    quiz.querySelector(".quiz-check").addEventListener("click", () => {
      const answer = quiz.querySelector("input:checked");
      const result = quiz.querySelector(".quiz-result");
      quiz.querySelector(".quiz-correct")?.classList.remove("quiz-correct");
      if (!answer) {
        result.textContent = "Choose an answer first.";
        return;
      }
      if (answer.value !== quiz.dataset.answer) {
        result.textContent = "Try again.";
        return;
      }
      if (!quiz.dataset.explanation) {
        result.textContent = "Correct.";
        return;
      }
      answer.closest("label")?.classList.add("quiz-correct");
      const explanation = document.createElement("div");
      explanation.textContent = quiz.dataset.explanation;
      result.replaceChildren("✓ Correct.", explanation);
    });
  });
}

if (typeof document$ === "undefined") bindQuizzes();
else document$.subscribe(bindQuizzes);
