// Marks a topic as the learner's current topic (dashboard uses it).
import { getCurrentTopic, getTopics, saveTopic, setCurrentTopic, today } from '../lib/storage';
import { useStore } from '../lib/useStore';

export default function StartTopic({ topic }: { topic: string }) {
  const current = useStore(() => getCurrentTopic() ?? null, null);
  if (current === topic) return <p className="muted">This is your current topic.</p>;
  return (
    <button
      type="button"
      className="secondary"
      onClick={() => {
        if (!getTopics()[topic]?.started) saveTopic(topic, { started: today() });
        setCurrentTopic(topic);
      }}
    >
      Make this my current topic
    </button>
  );
}
