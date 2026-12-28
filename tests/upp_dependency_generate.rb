#!/usr/bin/env ruby
# Exercise actual full-header generation with the invoker's file visited first.
# No SDK headers or declarations are supplied by this fixture.
if ARGV.length != 1
  abort 'usage: ruby tests/upp_dependency_generate.rb OUTPUT'
end
output = File.expand_path(ARGV.fetch(0))
ARGV.replace(['-G', 'CIncludes', '-o', output])

class << Dir
  alias_method :upp_original_glob, :glob
  def glob(pattern, *args, &block)
    return upp_original_glob(pattern, *args, &block) unless pattern == 'defs/*.yaml'
    # Reverse the normal dependency-friendly visitation order deliberately.
    files = upp_original_glob(pattern, *args).sort_by do |file|
      [file.end_with?('/Navigation.yaml') ? 0 :
        (file.end_with?('/MixedMode.yaml') ? 2 : 1), file]
    end
    block ? files.each(&block) : files
  end
  ruby2_keywords(:glob) if respond_to?(:ruby2_keywords, true)
end

load './make-multiverse.rb'
header = File.read(File.join(output, 'CIncludes', 'Multiverse.h'))
declaration = header.index('CallUniversalProc(')
invocation = header.index('static __inline__ void InvokeNavEventUPP(')
raise 'Mixed Mode declaration missing or after inline invoker' unless
  declaration && invocation && declaration < invocation
puts 'upp_dependency_generate: PASS (Navigation first, MixedMode last)'
