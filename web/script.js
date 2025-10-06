/* =====================================================
   Scavenger Hunt Frontend Logic (Placeholder Backend)
   ===================================================== */

// Global state (frontend mirror of backend concept)
const GameState = {
  score: 0,
  totalClues: 0,
  currentClueIndex: 0, // 0-based
  clues: [], // { id, text, solved, hintsUsed }
  hintsUsed: 0,
  wrongAttempts: 0,
  timeRemaining: 300, // seconds
  timerId: null,
  running: false,
};

// Larger clue pool (mirrors backend CLUE_POOL)
const CLUE_POOL = [
  { id:1, text:'I have keys but no locks. I have space but no rooms. You can enter but can’t go outside. What am I?', answer:'keyboard', hints:["It's part of a computer.", "You press it a lot.", "It has letters."], points:50 },
  { id:2, text:'I speak without a mouth and hear without ears. What am I?', answer:'echo', hints:["It repeats.", "Mountains help it.", "Shouting helps you notice it."], points:40 },
  { id:3, text:'What has to be broken before you can use it?', answer:'egg', hints:["Fragile.", "Breakfast.", "Shell."], points:40 },
  { id:4, text:'I’m tall when I’m young, and I’m short when I’m old. What am I?', answer:'candle', hints:["It melts.", "Wax.", "Light."], points:40 },
  { id:5, text:'What month of the year has 28 days?', answer:'all', hints:["Trick question.", "Not just February.", "Every month has it."], points:30 },
  { id:6, text:'What can you catch but not throw?', answer:'cold', hints:["It's an illness.", "You get it from weather.", "It makes you shiver."], points:35 },
  { id:7, text:'What has a head, a tail, is brown, and has no legs?', answer:'penny', hints:["It's money.", "It's a coin.", "It's copper-colored."], points:45 },
  { id:8, text:'What gets wetter as it dries?', answer:'towel', hints:["It's used in the bathroom.", "It's made of fabric.", "It absorbs water."], points:40 },
  { id:9, text:'What has one eye but can’t see?', answer:'needle', hints:["It's used for sewing.", "It's sharp.", "It has a hole."], points:35 },
  { id:10, text:'What has a neck but no head?', answer:'bottle', hints:["It's used for drinking.", "It's made of glass.", "It holds liquid."], points:40 },
  { id:11, text:'What can travel around the world while staying in a corner?', answer:'stamp', hints:["It's on mail.", "It's small and square.", "It's adhesive."], points:45 },
  { id:12, text:'What has many teeth but can’t bite?', answer:'comb', hints:["It's used for hair.", "It's plastic or metal.", "It has prongs."], points:35 },
  { id:13, text:'What has a bottom at the top?', answer:'leg', hints:["It's part of the body.", "It's used for walking.", "It has a knee."], points:30 },
  { id:14, text:'What can you break without touching it?', answer:'promise', hints:["It's not physical.", "It's a commitment.", "It's made with words."], points:40 },
  { id:15, text:'What has a ring but no finger?', answer:'telephone', hints:["It's used for calling.", "It has a dial or buttons.", "It rings."], points:45 },
];

// Element references
const els = {
  screens: {
    title: document.getElementById('title-screen'),
    game: document.getElementById('game-screen')
  },
  buttons: {
    start: document.getElementById('btn-start'),
    rules: document.getElementById('btn-rules'),
    exit: document.getElementById('btn-exit'),
    showRules: document.getElementById('btn-show-rules'),
    closeModal: document.getElementById('modal-close'),
    exitGame: document.getElementById('btn-exit-game'),
    restart: document.getElementById('btn-restart'),
    returnTitle: document.getElementById('btn-return-title'),
    hint: document.getElementById('btn-hint')
  },
  modal: {
    overlay: document.getElementById('modal-overlay'),
    title: document.getElementById('modal-title'),
    body: document.getElementById('modal-body')
  },
  end: {
    banner: document.getElementById('endgame-banner'),
    title: document.getElementById('endgame-title'),
    summary: document.getElementById('endgame-summary')
  },
  hud: {
    score: document.getElementById('hud-score'),
    clueIndex: document.getElementById('hud-clue-index'),
    clueTotal: document.getElementById('hud-clue-total'),
    timer: document.getElementById('hud-timer')
  },
  form: {
    root: document.getElementById('answer-form'),
    input: document.getElementById('answer-input')
  },
  panels: {
    clueText: document.getElementById('clue-text'),
    feedback: document.getElementById('feedback'),
    hints: document.getElementById('stat-hints'),
    wrongs: document.getElementById('stat-wrongs')
  }
};

/* =========================
   UI Screen Management
   ========================= */
function showScreen(name) {
  Object.values(els.screens).forEach(el => el.classList.add('hidden'));
  Object.values(els.screens).forEach(el => el.classList.remove('active'));
  const target = els.screens[name];
  if (target) { target.classList.remove('hidden'); target.classList.add('active'); }
}

function openModal() { els.modal.overlay.classList.remove('hidden'); }
function closeModal() { els.modal.overlay.classList.add('hidden'); }

function showEndGame(win, message) {
  els.end.title.textContent = win ? 'You Win! 🎉' : 'Game Over';
  els.end.summary.textContent = message || (win ? 'All clues solved!' : 'Time expired.');
  els.end.banner.classList.remove('hidden');
  stopTimer();
  GameState.running = false;
}

/* =========================
   Initialization & Backend
   ========================= */
async function fetchInitialState() {
  // Placeholder fetch to backend C service (to be implemented)
  // const res = await fetch('/game/init');
  // const data = await res.json();
  // For now, mock some clues identical to backend concept
  // Randomly select 5 clues from the pool
  const selectedIndices = [];
  const used = new Set();
  while (selectedIndices.length < 5 && selectedIndices.length < CLUE_POOL.length) {
    const randIdx = Math.floor(Math.random() * CLUE_POOL.length);
    if (!used.has(randIdx)) {
      used.add(randIdx);
      selectedIndices.push(randIdx);
    }
  }
  const selectedClues = selectedIndices.map(idx => ({ ...CLUE_POOL[idx], solved: false, hintsUsed: 0 }));
  return {
    totalClues: selectedClues.length,
    clues: selectedClues,
    time: 300,
  };
}

async function startGame() {
  const data = await fetchInitialState();
  GameState.score = 0;
  GameState.currentClueIndex = 0;
  GameState.clues = data.clues.map(c => ({ ...c, hintsUsed:0 }));
  GameState.totalClues = data.totalClues;
  GameState.hintsUsed = 0;
  GameState.wrongAttempts = 0;
  GameState.timeRemaining = data.time;
  GameState.running = true;
  updateHUD();
  updateCluePanel();
  showScreen('game');
  startTimer();
  els.form.input.focus();
}

/* =========================
   ========================= */
function startTimer() {
  stopTimer();
  GameState.timerId = setInterval(() => {
    if (!GameState.running) return;
    GameState.timeRemaining--;
    if (GameState.timeRemaining <= 0) {
      GameState.timeRemaining = 0;
      updateTimerDisplay();
      showEndGame(false, 'Out of time!');
      return;
    }
    updateTimerDisplay();
  }, 1000);
}
function stopTimer() { if (GameState.timerId) { clearInterval(GameState.timerId); GameState.timerId = null; } }

function updateTimerDisplay() {
  const m = Math.floor(GameState.timeRemaining / 60);
  const s = GameState.timeRemaining % 60;
  els.hud.timer.textContent = `${String(m).padStart(2,'0')}:${String(s).padStart(2,'0')}`;
}

/* =========================
   Rendering Functions
   ========================= */
function updateHUD() {
  els.hud.score.textContent = GameState.score;
  els.hud.clueIndex.textContent = GameState.currentClueIndex + 1;
  els.hud.clueTotal.textContent = GameState.totalClues;
  updateTimerDisplay();
  els.panels.hints.textContent = GameState.hintsUsed;
  els.panels.wrongs.textContent = GameState.wrongAttempts;
}

function updateCluePanel() {
  const clue = GameState.clues[GameState.currentClueIndex];
  if (!clue) {
    els.panels.clueText.textContent = 'No active clue.';
    return;
  }
  els.panels.clueText.textContent = clue.text;
  els.panels.feedback.textContent = '';
  els.panels.feedback.className = 'feedback';
  els.form.input.value = '';
}

// Progress list removed from UI per request; function no longer needed.

/* =========================
   Gameplay Actions
   ========================= */
function submitAnswer(answer) {
  const clue = GameState.clues[GameState.currentClueIndex];
  if (!clue || clue.solved || !GameState.running) return;

  // Placeholder backend call
  // fetch('/game/solve', { method:'POST', body: JSON.stringify({ id: clue.id, answer }) })
  //   .then(r => r.json())
  //   .then(handleSolveResult)
  // For now: simple local check (mirrors backend answers)
  const normalized = answer.trim().toLowerCase();
  if (normalized === clue.answer) {
    clue.solved = true;
    GameState.score += clue.points;
    showFeedback('Correct!', 'success');
    if (GameState.clues.every(c => c.solved)) {
      showEndGame(true, `All clues solved! Final score: ${GameState.score}`);
    } else {
      advanceToNextClue();
    }
  } else {
    GameState.wrongAttempts++;
    GameState.score = Math.max(0, GameState.score - 10);
    showFeedback('Incorrect. -10 points.', 'error');
  }
  updateHUD();
  rebuildProgressList();
}

function scoreForClue(id) {
  switch(id) { case 1: return 50; case 2: return 40; case 3: return 40; case 4: return 40; case 5: return 30; default: return 10; }
}

function advanceToNextClue() {
  for (let i = GameState.currentClueIndex + 1; i < GameState.clues.length; i++) {
    if (!GameState.clues[i].solved) { GameState.currentClueIndex = i; updateHUD(); updateCluePanel(); return; }
  }
  // If none ahead, search from start (future flexibility)
  for (let i = 0; i < GameState.clues.length; i++) {
    if (!GameState.clues[i].solved) { GameState.currentClueIndex = i; updateHUD(); updateCluePanel(); return; }
  }
}

function requestHint() {
  const clue = GameState.clues[GameState.currentClueIndex];
  if (!clue || clue.solved) return;
  if (clue.hintsUsed >= clue.hints.length) {
    showFeedback('No more hints for this clue.', 'hint');
    return;
  }
  const hint = clue.hints[clue.hintsUsed];
  // Penalty scaling 5 / 10 / 15
  const penaltyTable = [5,10,15];
  const penalty = penaltyTable[Math.min(clue.hintsUsed, penaltyTable.length-1)];
  GameState.score = Math.max(0, GameState.score - penalty);
  clue.hintsUsed++;
  GameState.hintsUsed++;
  showFeedback(`Hint: ${hint} (-${penalty})`, 'hint');
  updateHUD();
  rebuildProgressList();
}

/* =========================
   Feedback Helpers
   ========================= */
function showFeedback(msg, type) {
  els.panels.feedback.textContent = msg;
  els.panels.feedback.className = 'feedback ' + (type || '');
}

/* =========================
   Event Listeners
   ========================= */
els.buttons.start.addEventListener('click', () => startGame());
els.buttons.rules.addEventListener('click', () => openModal());
els.buttons.showRules.addEventListener('click', () => openModal());
els.buttons.closeModal.addEventListener('click', () => closeModal());
els.buttons.exit.addEventListener('click', () => {
  // Placeholder: could close tab or show message
  alert('Thanks for checking out Scavenger Hunt!');
});
els.buttons.exitGame.addEventListener('click', () => {
  showScreen('title');
  stopTimer();
  els.end.banner.classList.add('hidden');
});
els.buttons.restart.addEventListener('click', () => { els.end.banner.classList.add('hidden'); startGame(); });
els.buttons.returnTitle.addEventListener('click', () => { els.end.banner.classList.add('hidden'); showScreen('title'); });
els.buttons.hint.addEventListener('click', () => requestHint());

els.form.root.addEventListener('submit', (e) => {
  e.preventDefault();
  const answer = els.form.input.value;
  if (answer.trim() === '') return;
  submitAnswer(answer);
});

// Keyboard shortcuts (optional)
document.addEventListener('keydown', (e) => {
  if (!GameState.running) return;
  if (e.key === 'Escape' && !els.modal.overlay.classList.contains('hidden')) {
    closeModal();
  }
});

// Initial
showScreen('title');
updateTimerDisplay();
