export const meta = {
  name: 'land-from-queue',
  description: 'Land Viewtiful Joe functions from the shared queue, largest first: one worker per task in a private copy, gated import into main, then a review of the comments',
  phases: [
    { title: 'Land', detail: 'each slot takes the next task until its share is done or the queue is empty' },
    { title: 'Review', detail: 'check the landed sources for false comments and unsafe C' },
  ],
}
// EXAMPLE. This is not a Node script. It runs only as a workflow script of Claude Code, which provides args, agent,
// parallel, phase and log. For another product keep the ideas: the two prompts, the report format, and the stop after
// repeated failures.
// args: { repo: full path of the main checkout, slots: workers at once, first: number of the first slot, tasks: how many
// tasks to take in all }. Write the queue first (makequeue.py).
const { repo: REPO, slots: SLOTS, first: FIRST = 1 } = args
const VJ = `python3 '${REPO}/tools/landing/vj.py'`
let left = args.tasks // how many tasks this run may take in all
const RESULT = { type: 'object', required: ['queue_empty', 'functions'], properties: {
  queue_empty: { type: 'boolean', description: 'true only if `VJ next` printed QUEUE EMPTY' },
  functions: { type: 'array', items: { type: 'object', required: ['fn', 'status', 'commit', 'summary', 'remaining', 'technique'], properties: {
    fn: { type: 'string' },
    status: { type: 'string', enum: ['landed', 'parked', 'blocked'], description: 'landed only if `VJ finish` printed LANDED or said it is already linked in main; blocked if something outside the function stopped you' },
    commit: { type: 'string', description: 'the commit VJ finish printed, or `merged`; else empty' },
    summary: { type: 'string', description: 'one sentence: any neighbour merged, placeholder added or matching aid used; empty if none' },
    remaining: { type: 'string', description: 'if not landed: score, what still differs and the best idea left; else empty' },
    technique: { type: 'string', description: 'a matching technique that is NOT already in docs/TECHNIQUES.md or docs/MATCHING_GUIDE.md and would help on other functions, in two short sentences naming the symptom and the fix; else empty' } } } } } }
const landed = [], notLanded = []
let deaths = 0, empty = false
async function worker(slot) {
  while (left > 0 && !empty && deaths < SLOTS + 2) {
    left--
    const r = await agent(`Read ${REPO}/tools/landing/BRIEF.md first and follow it exactly.\n\nYour slot number: ${slot}. VJ = \`${VJ}\`. Begin with \`${VJ} next ${slot}\`. Report every function of your task.`, { label: `slot ${slot}`, phase: 'Land', schema: RESULT })
    if (!r) { deaths++; log(`slot ${slot}: worker ended without a report (${deaths} in a row)`); continue }
    deaths = 0
    if (r.queue_empty) { empty = true; break }
    for (const f of r.functions) (f.status === 'landed' ? landed : notLanded).push(f)
    log(`${r.functions.map(f => `${f.fn} ${f.status}`).join(', ')} (${landed.length} landed)`)
  }
}
phase('Land')
await parallel(Array.from({ length: SLOTS }, (_, i) => () => worker(FIRST + i)))
if (deaths >= SLOTS + 2) log('stopped early: every worker ended without a report (outage or usage limit)')
phase('Review')
// apply the fixes that come back with `vj.py fixes FILE.json`, which refuses any that change code
const FIXES = { type: 'object', required: ['fixes', 'code_concerns'], properties: {
  fixes: { type: 'array', items: { type: 'object', required: ['file', 'old', 'new', 'why'], properties: { file: { type: 'string', description: 'path from the repository root' }, old: { type: 'string', description: 'exact comment text, occurring once in the file' }, new: { type: 'string' }, why: { type: 'string' } } } },
  code_concerns: { type: 'array', items: { type: 'string' }, description: 'only real findings, one line each: uninitialised reads, invented behaviour, unlabelled matching aids, leftovers; file and line' } } }
const seen = new Set(), commits = landed.filter(x => x.commit && x.commit !== 'merged' && !seen.has(x.commit) && seen.add(x.commit))
const groups = Math.ceil(commits.length / 14)
const reviews = (await parallel(Array.from({ length: groups }, (_, g) => () => agent(`In ${REPO} (a matching decompilation; READ ONLY for you: no edits, no builds, no git changes) these functions were just linked: ${commits.filter((_, i) => i % groups === g).map(x => `${x.fn} (commit ${x.commit})`).join(', ')}. They are proven to compile to the original bytes, so don't check matching. Work economically and read each one's diff (\`git show COMMIT -- src include\`) and look for: comments that are false or state a guess as fact (check claims about neighbours against config/GVJE08/splits.txt, and field meanings against other linked sources); reads of uninitialised variables; unlabelled matching aids (register pins, empty asm, dummy volatile, dead statements); leftovers; mentions of an agent or its tools. Propose comment-only fixes, short and exact. Report nothing you have not checked. Skip matters of taste.`, { label: `review:${g + 1}`, phase: 'Review', schema: FIXES })))).filter(Boolean)
return { landed: landed.length, not_landed: notLanded.map(f => `${f.fn}: ${(f.remaining || f.summary).slice(0, 140)}`), queue_empty: empty, outage: deaths >= SLOTS + 2, reviews: reviews.length, of: groups,
  techniques: landed.map(f => f.technique).filter(Boolean), fixes: reviews.flatMap(r => r.fixes), code_concerns: reviews.flatMap(r => r.code_concerns) }
