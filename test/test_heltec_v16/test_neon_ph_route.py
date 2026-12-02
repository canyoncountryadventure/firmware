from pathlib import Path
s=Path('src/modules/HoboHttpGatewayModule.cpp').read_text()
f=s[s.index('bool HoboHttpGatewayModule::enqueueMX2501('):s.index('bool HoboHttpGatewayModule::enqueueEnvironment(')]
assert 'from == SWELL_NODE || from == MILL_CREEK_NODE' in f
assert 'job.cloudOnly=!watershedPH;' in f
assert '(job.cloudOnly ? cloudQueue : uploadQueue).enqueue(job,0)' in f
assert 'cca_ph1::parse' in f
assert '!watershedPH && cloudQueue.numUsed()' in f
print('PC/MC PH1 direct Neon route and Cloudflare companion isolation verified in source')
